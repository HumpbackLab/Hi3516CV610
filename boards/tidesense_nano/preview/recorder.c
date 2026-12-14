// SPDX-License-Identifier: Apache-2.0
#define _GNU_SOURCE
#include "camera.h"

#include <errno.h>
#include <fcntl.h>
#include <inttypes.h>
#include <netinet/in.h>
#include <poll.h>
#include <setjmp.h>
#include <signal.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/file.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/un.h>
#include <time.h>
#include <unistd.h>

#include <jpeglib.h>

#include "sdk_module_init.h"
#include "ss_mpi_ive.h"
#include "ss_mpi_sys_mem.h"

enum {
    FRAME_INTERVAL_MS = 200,
    CONTROL_IDLE_MS = 30000,
    HTTP_CLIENTS = 3,
    CLIENT_IO_MS = 150,
};

struct jpeg_frame {
    struct jpeg_compress_struct encoder;
    struct jpeg_error_mgr error;
    jmp_buf failure;
    FILE *output;
    char *data;
    size_t size;
};

struct preview_luma {
    void *memory;
    td_phys_addr_t physical;
    unsigned frame_size;
    bool initialized;
    ot_svp_src_img input;
    ot_svp_dst_img output;
    ot_svp_src_mem_info lookup;
};

/* sRGB of the linear OV9281 sample after subtracting its 16/255 black level.
 * IVE applies this curve to each MONO8 frame before JPEG encoding. */
static const uint8_t display_luma[OT_IVE_MAP_NUM] = {
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
      0,  13,  23,  29,  35,  40,  44,  48,  51,  55,  58,  61,  63,  66,  68,  71,
     73,  75,  78,  80,  82,  84,  86,  87,  89,  91,  93,  94,  96,  98,  99, 101,
    102, 104, 105, 107, 108, 110, 111, 112, 114, 115, 116, 118, 119, 120, 121, 123,
    124, 125, 126, 127, 128, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140,
    141, 142, 143, 144, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156,
    156, 157, 158, 159, 160, 161, 162, 163, 163, 164, 165, 166, 167, 168, 168, 169,
    170, 171, 172, 172, 173, 174, 175, 175, 176, 177, 178, 178, 179, 180, 181, 181,
    182, 183, 184, 184, 185, 186, 186, 187, 188, 189, 189, 190, 191, 191, 192, 193,
    193, 194, 195, 195, 196, 197, 197, 198, 199, 199, 200, 201, 201, 202, 203, 203,
    204, 204, 205, 206, 206, 207, 208, 208, 209, 209, 210, 211, 211, 212, 212, 213,
    214, 214, 215, 215, 216, 217, 217, 218, 218, 219, 219, 220, 221, 221, 222, 222,
    223, 223, 224, 224, 225, 226, 226, 227, 227, 228, 228, 229, 229, 230, 230, 231,
    232, 232, 233, 233, 234, 234, 235, 235, 236, 236, 237, 237, 238, 238, 239, 239,
    240, 240, 241, 241, 242, 242, 243, 243, 244, 244, 245, 245, 246, 246, 247, 247,
    248, 248, 249, 249, 250, 250, 251, 251, 252, 252, 253, 253, 254, 254, 255, 255,
};

struct viewer {
    int fd;
    size_t used;
    char request[2048];
    int64_t deadline;
    bool streaming;
};

struct session {
    struct viewer viewers[HTTP_CLIENTS];
    struct camera *camera;
    const char *socket_path;
    char stream_path[sizeof("/" "01234567890123456789012345678901" "/stream.mjpg")];
    int http;
    int control;
    int relay;
    size_t control_used;
    char command[256];
    unsigned port;
    unsigned width, height;
    uint64_t sequence;
    int64_t last_control;
    bool done;
    struct jpeg_frame jpeg;
    struct preview_luma luma;
};

static volatile sig_atomic_t interrupted;

static void on_signal(int signal_number)
{
    (void)signal_number;
    interrupted = 1;
}

static int64_t monotonic_ms(void)
{
    struct timespec now;
    clock_gettime(CLOCK_MONOTONIC, &now);
    return (int64_t)now.tv_sec * 1000 + now.tv_nsec / 1000000;
}

static void jpeg_failure(j_common_ptr encoder)
{
    struct jpeg_frame *frame = encoder->client_data;
    (*encoder->err->output_message)(encoder);
    longjmp(frame->failure, 1);
}

static int check_ive(td_s32 status, const char *operation)
{
    if (status == TD_SUCCESS)
        return 0;
    fprintf(stderr, "Preview IVE %s: 0x%08x\n", operation, (unsigned)status);
    return -1;
}

static int preview_luma_open(struct preview_luma *luma, unsigned width, unsigned height)
{
    ive_module_params_s params = {.power_save_en = 1, .mod_node_num = OT_IVE_DEFAULT_NODE_NUM};
    if (check_ive(ot_ive_mod_init(&params), "init"))
        return -1;
    luma->initialized = true;
    const unsigned size = width * height;
    luma->frame_size = size;
    if (check_ive(ss_mpi_sys_mmz_alloc_cached(&luma->physical, &luma->memory, "nano-preview-ive", NULL,
                                             2 * size + sizeof(display_luma)), "allocate"))
        return -1;

    luma->input = (ot_svp_src_img){.phys_addr = {luma->physical}, .virt_addr = {(uintptr_t)luma->memory},
        .width = width, .height = height, .stride = {width}, .type = OT_SVP_IMG_TYPE_U8C1};
    luma->output = luma->input;
    luma->output.phys_addr[0] += size;
    luma->output.virt_addr[0] += size;
    void *lut = (uint8_t *)luma->memory + 2 * size;
    luma->lookup = (ot_svp_src_mem_info){.phys_addr = luma->physical + 2 * size,
                                       .virt_addr = (uintptr_t)lut, .size = sizeof(display_luma)};
    memcpy(lut, display_luma, sizeof(display_luma));
    return check_ive(ss_mpi_sys_flush_cache(luma->lookup.phys_addr, lut, luma->lookup.size), "flush LUT");
}

static const uint8_t *preview_luma_apply(struct preview_luma *luma)
{
    ot_ive_handle handle = 0;
    td_bool complete = TD_FALSE;
    const ot_ive_map_ctrl control = {.mode = OT_IVE_MAP_MODE_U8};
    void *output = (void *)(uintptr_t)luma->output.virt_addr[0];
    if (check_ive(ss_mpi_sys_flush_cache(luma->input.phys_addr[0], luma->memory, luma->frame_size), "flush input") ||
        check_ive(ss_mpi_ive_map(&handle, &luma->input, &luma->lookup, &luma->output, &control, TD_TRUE), "map") ||
        check_ive(ss_mpi_ive_query(handle, &complete, TD_TRUE), "wait") || !complete ||
        check_ive(ss_mpi_sys_flush_cache(luma->output.phys_addr[0], output, luma->frame_size), "sync output"))
        return NULL;
    return output;
}

static void preview_luma_close(struct preview_luma *luma)
{
    if (luma->memory)
        ss_mpi_sys_mmz_free(luma->physical, luma->memory);
    if (luma->initialized) {
        ot_ive_mod_exit();
    }
}

static int encode_jpeg(struct jpeg_frame *frame, const uint8_t *pixels, unsigned width, unsigned height)
{
    if (setjmp(frame->failure)) {
        jpeg_abort_compress(&frame->encoder);
        if (frame->output) {
            fclose(frame->output);
            frame->output = NULL;
        }
        return -1;
    }
    if (frame->encoder.mem == NULL) {
        frame->encoder.err = jpeg_std_error(&frame->error);
        frame->error.error_exit = jpeg_failure;
        frame->encoder.client_data = frame;
        jpeg_create_compress(&frame->encoder);
    }
    free(frame->data);
    frame->data = NULL;
    frame->size = 0;
    frame->output = open_memstream(&frame->data, &frame->size);
    if (!frame->output) {
        perror("allocate JPEG output");
        return -1;
    }
    jpeg_stdio_dest(&frame->encoder, frame->output);
    frame->encoder.image_width = width;
    frame->encoder.image_height = height;
    frame->encoder.input_components = 1;
    frame->encoder.in_color_space = JCS_GRAYSCALE;
    jpeg_set_defaults(&frame->encoder);
    jpeg_set_quality(&frame->encoder, 75, TRUE);
    jpeg_start_compress(&frame->encoder, TRUE);
    while (frame->encoder.next_scanline < frame->encoder.image_height) {
        const JSAMPLE *source = pixels + frame->encoder.next_scanline * width;
        JSAMPROW row = (JSAMPROW)source;
        jpeg_write_scanlines(&frame->encoder, &row, 1);
    }
    jpeg_finish_compress(&frame->encoder);
    int result = fclose(frame->output);
    frame->output = NULL;
    return result;
}

static int send_bytes(int fd, const void *data, size_t size, int64_t deadline)
{
    const char *bytes = data;
    while (size && !interrupted) {
        ssize_t sent = send(fd, bytes, size, MSG_NOSIGNAL | MSG_DONTWAIT);
        if (sent > 0) {
            bytes += sent;
            size -= (size_t)sent;
        } else if (sent < 0 && errno == EAGAIN) {
            int64_t remaining = deadline - monotonic_ms();
            struct pollfd poller = {.fd = fd, .events = POLLOUT};
            if (remaining <= 0 || poll(&poller, 1, (int)remaining) <= 0 ||
                !(poller.revents & POLLOUT))
                return -1;
        } else if (sent >= 0 || errno != EINTR) {
            return -1;
        }
    }
    return size ? -1 : 0;
}

static void close_fd(int *fd)
{
    if (*fd >= 0)
        close(*fd);
    *fd = -1;
}

static int http_open(struct session *session)
{
    struct sockaddr_in address = {.sin_family = AF_INET, .sin_addr.s_addr = htonl(INADDR_ANY)};
    socklen_t length = sizeof(address);
    session->http = socket(AF_INET, SOCK_STREAM | SOCK_NONBLOCK | SOCK_CLOEXEC, 0);
    if (session->http < 0 ||
        bind(session->http, (struct sockaddr *)&address, length) < 0 ||
        listen(session->http, HTTP_CLIENTS) < 0 ||
        getsockname(session->http, (struct sockaddr *)&address, &length) < 0) {
        perror("MJPEG socket");
        return -1;
    }
    session->port = ntohs(address.sin_port);
    return 0;
}

static int make_unix_address(struct sockaddr_un *address, const char *path)
{
    if (path[0] != '/' || strlen(path) >= sizeof(address->sun_path)) {
        fputs("Expected an absolute Unix socket path that fits sun_path\n", stderr);
        return -1;
    }
    *address = (struct sockaddr_un){.sun_family = AF_UNIX};
    strcpy(address->sun_path, path);
    return 0;
}

static int control_open(struct session *session, const struct sockaddr_un *address)
{
    session->control = socket(AF_UNIX, SOCK_STREAM | SOCK_NONBLOCK | SOCK_CLOEXEC, 0);
    if (session->control < 0 ||
        bind(session->control, (const struct sockaddr *)address, sizeof(*address)) < 0) {
        perror("bind preview control socket");
        return -1;
    }
    session->socket_path = address->sun_path;
    if (chmod(session->socket_path, 0600) < 0 || listen(session->control, 4) < 0) {
        perror("listen on preview control socket");
        return -1;
    }
    return 0;
}

static int control_reply(struct session *session)
{
    char reply[256];
    char command[16];
    int end = 0;

    if (sscanf(session->command, " { \"command\" : \"%15[a-z]\" } %n", command, &end) != 1 ||
        !end || session->command[end] ||
        (strcmp(command, "status") != 0 && strcmp(command, "close") != 0)) {
        strcpy(reply, "{\"ok\":false,\"error\":\"Expected status or close\"}\n");
    } else {
        session->last_control = monotonic_ms();
        snprintf(reply, sizeof(reply),
                 "{\"ok\":true,\"state\":\"preview\",\"preview_port\":%u,"
                 "\"sequence\":%" PRIu64 ",\"width\":%u,\"height\":%u,\"camera_mask\":1}\n",
                 session->port, session->sequence, session->width, session->height);
        session->done = strcmp(command, "close") == 0;
    }
    return send_bytes(session->relay, reply, strlen(reply), monotonic_ms() + CLIENT_IO_MS);
}

static void control_read(struct session *session)
{
    char bytes[256];
    ssize_t count = recv(session->relay, bytes, sizeof(bytes), 0);
    if (count < 0 && (errno == EAGAIN || errno == EINTR))
        return;
    if (count <= 0)
        close_fd(&session->relay);

    for (ssize_t i = 0; i < count && !session->done; ++i) {
        if (bytes[i] == '\n') {
            session->command[session->control_used] = '\0';
            session->control_used = 0;
            if (control_reply(session)) {
                close_fd(&session->relay);
                return;
            }
        } else if (!bytes[i] || session->control_used == sizeof(session->command) - 1) {
            close_fd(&session->relay);
            return;
        } else {
            session->command[session->control_used++] = bytes[i];
        }
    }
}

static void http_accept(struct session *session)
{
    int fd = accept4(session->http, NULL, NULL, SOCK_NONBLOCK | SOCK_CLOEXEC);
    if (fd < 0)
        return;

    for (size_t i = 0; i < HTTP_CLIENTS; ++i) {
        if (session->viewers[i].fd < 0) {
            int send_buffer = 32768;
            setsockopt(fd, SOL_SOCKET, SO_SNDBUF, &send_buffer, sizeof(send_buffer));
            session->viewers[i] = (struct viewer){.fd = fd, .deadline = monotonic_ms() + 2000};
            return;
        }
    }
    close(fd);
}

static void http_read(const struct session *session, struct viewer *viewer)
{
    size_t capacity = sizeof(viewer->request) - 1 - viewer->used;
    ssize_t bytes = recv(viewer->fd, viewer->request + viewer->used, capacity, 0);
    if (bytes < 0 && (errno == EAGAIN || errno == EINTR))
        return;
    if (bytes <= 0 || viewer->streaming) {
        close_fd(&viewer->fd);
        return;
    }
    viewer->used += (size_t)bytes;
    viewer->request[viewer->used] = '\0';
    if (!strstr(viewer->request, "\r\n\r\n"))
        return;

    char expected[sizeof(session->stream_path) + 32];
    snprintf(expected, sizeof(expected), "GET %s HTTP/1.", session->stream_path);
    if (strncmp(viewer->request, expected, strlen(expected)) != 0) {
        static const char reply[] = "HTTP/1.1 404 Not Found\r\nContent-Length: 0\r\nConnection: close\r\n\r\n";
        send_bytes(viewer->fd, reply, sizeof(reply) - 1, monotonic_ms() + CLIENT_IO_MS);
        close_fd(&viewer->fd);
        return;
    }
    static const char header[] =
        "HTTP/1.1 200 OK\r\n"
        "Cache-Control: no-store\r\n"
        "Access-Control-Allow-Origin: *\r\n"
        "Connection: close\r\n"
        "Content-Type: multipart/x-mixed-replace; boundary=tideframe\r\n\r\n";
    if (send_bytes(viewer->fd, header, sizeof(header) - 1, monotonic_ms() + CLIENT_IO_MS)) {
        close_fd(&viewer->fd);
        return;
    }
    viewer->streaming = true;
}

static void send_frame(struct session *session)
{
    struct jpeg_frame *frame = &session->jpeg;
    char header[160];
    int size = snprintf(header, sizeof(header),
                        "--tideframe\r\nContent-Type: image/jpeg\r\nContent-Length: %zu\r\n"
                        "X-Sequence: %" PRIu64 "\r\n\r\n", frame->size, session->sequence);
    for (size_t i = 0; i < HTTP_CLIENTS; ++i) {
        struct viewer *viewer = &session->viewers[i];
        if (viewer->fd < 0 || !viewer->streaming)
            continue;
        int64_t deadline = monotonic_ms() + CLIENT_IO_MS;
        if (send_bytes(viewer->fd, header, (size_t)size, deadline) ||
            send_bytes(viewer->fd, frame->data, frame->size, deadline) ||
            send_bytes(viewer->fd, "\r\n", 2, deadline))
            close_fd(&viewer->fd);
    }
}

static void service_clients(struct session *session)
{
    struct pollfd fds[3 + HTTP_CLIENTS] = {
        {.fd = session->control, .events = POLLIN},
        {.fd = session->http, .events = POLLIN},
        {.fd = session->relay, .events = POLLIN},
    };
    for (size_t i = 0; i < HTTP_CLIENTS; ++i)
        fds[3 + i] = (struct pollfd){.fd = session->viewers[i].fd, .events = POLLIN};
    if (poll(fds, 3 + HTTP_CLIENTS, 30) < 0)
        return;

    if (fds[2].revents)
        control_read(session);
    if (fds[0].revents & POLLIN) {
        int relay = accept4(session->control, NULL, NULL, SOCK_NONBLOCK | SOCK_CLOEXEC);
        if (relay >= 0) {
            close_fd(&session->relay);
            session->relay = relay;
            session->control_used = 0;
        }
    }
    for (size_t i = 0; i < HTTP_CLIENTS; ++i) {
        struct viewer *viewer = &session->viewers[i];
        if (fds[3 + i].revents)
            http_read(session, viewer);
        if (viewer->fd >= 0 && !viewer->streaming && monotonic_ms() >= viewer->deadline)
            close_fd(&viewer->fd);
    }
    if (fds[1].revents & POLLIN)
        http_accept(session);
}

static int preview_loop(struct session *session, uint8_t *pixels)
{
    int64_t next_frame = monotonic_ms();
    unsigned misses = 0;
    session->last_control = next_frame;
    while (!interrupted && !session->done) {
        service_clients(session);
        int64_t now = monotonic_ms();
        if (now - session->last_control >= CONTROL_IDLE_MS)
            break;
        if (session->done || now < next_frame)
            continue;

        next_frame = now + FRAME_INTERVAL_MS;
        if (camera_read(session->camera, pixels)) {
            if (++misses >= 10)
                return -1;
            continue;
        }
        misses = 0;
        ++session->sequence;
        for (size_t i = 0; i < HTTP_CLIENTS; ++i) {
            if (session->viewers[i].fd >= 0 && session->viewers[i].streaming) {
                const uint8_t *display = preview_luma_apply(&session->luma);
                if (!display || encode_jpeg(&session->jpeg, display, session->width, session->height))
                    return -1;
                send_frame(session);
                break;
            }
        }
    }
    return 0;
}

static int run_session(const char *path, const char *token, unsigned width, unsigned height)
{
    struct sockaddr_un address;
    if (make_unix_address(&address, path) || strlen(token) != 32 ||
        strspn(token, "0123456789abcdef") != 32) {
        fputs("Expected a 32-digit lowercase hexadecimal HTTP token\n", stderr);
        return 1;
    }
    int lock = open("/run/tidesense-nano-camera.lock", O_CREAT | O_NOFOLLOW | O_RDWR | O_CLOEXEC, 0600);
    if (lock < 0 || flock(lock, LOCK_EX | LOCK_NB) < 0) {
        fputs("Camera is in use or cannot be locked\n", stderr);
        close_fd(&lock);
        return 1;
    }

    struct session session = {.http = -1, .control = -1, .relay = -1, .width = width, .height = height};
    int result = 1;
    for (size_t i = 0; i < HTTP_CLIENTS; ++i)
        session.viewers[i].fd = -1;
    snprintf(session.stream_path, sizeof(session.stream_path), "/%s/stream.mjpg", token);

    struct camera_options options = {.width = width, .height = height};
    session.camera = camera_open_with_options(&options);
    if (session.camera && !preview_luma_open(&session.luma, width, height) && !http_open(&session)) {
        uint8_t *pixels = session.luma.memory;
        for (unsigned attempt = 0; attempt < 10 && !interrupted; ++attempt) {
            if (camera_read(session.camera, pixels) == 0) {
                session.sequence = 1;
                if (control_open(&session, &address) == 0)
                    result = preview_loop(&session, pixels) != 0;
                break;
            }
        }
    }

    for (size_t i = 0; i < HTTP_CLIENTS; ++i)
        close_fd(&session.viewers[i].fd);
    close_fd(&session.relay);
    close_fd(&session.control);
    close_fd(&session.http);
    if (session.socket_path)
        unlink(session.socket_path);
    jpeg_destroy_compress(&session.jpeg.encoder);
    free(session.jpeg.data);
    preview_luma_close(&session.luma);
    camera_close(session.camera);
    close_fd(&lock);
    return result;
}

static int relay_control(const char *path)
{
    struct sockaddr_un address;
    if (make_unix_address(&address, path))
        return 1;
    int fd = socket(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0);
    if (fd < 0 || connect(fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("connect preview control socket");
        close_fd(&fd);
        return 1;
    }

    struct pollfd channels[] = {{.fd = STDIN_FILENO, .events = POLLIN}, {.fd = fd, .events = POLLIN}};
    while (!interrupted) {
        int ready = poll(channels, 2, -1);
        if (ready < 0) {
            if (errno == EINTR)
                continue;
            break;
        }
        for (size_t i = 0; i < sizeof(channels) / sizeof(channels[0]); ++i) {
            if (!channels[i].revents)
                continue;
            char bytes[1024];
            ssize_t count = read(channels[i].fd, bytes, sizeof(bytes));
            if (count <= 0) {
                if (i == 0 && count == 0) {
                    shutdown(fd, SHUT_WR);
                    channels[0].fd = -1;
                    continue;
                }
                close(fd);
                return count < 0;
            }
            int output = i ? STDOUT_FILENO : fd;
            for (ssize_t offset = 0; offset < count;) {
                ssize_t written = write(output, bytes + offset, (size_t)(count - offset));
                if (written <= 0) {
                    close(fd);
                    return 1;
                }
                offset += written;
            }
        }
    }
    close(fd);
    return 0;
}

int main(int argc, char **argv)
{
    const struct sigaction stop = {.sa_handler = on_signal};
    sigaction(SIGTERM, &stop, NULL);
    sigaction(SIGINT, &stop, NULL);
    sigaction(SIGHUP, &stop, NULL);
    signal(SIGPIPE, SIG_IGN);
    umask(0077);

    if (argc == 3 && strcmp(argv[1], "--relay") == 0)
        return relay_control(argv[2]);

    const char *path = NULL, *token = NULL;
    const char *width = NULL, *height = NULL;
    if (argc == 10 && strcmp(argv[1], "--session") == 0) {
        for (int i = 2; i < argc; i += 2) {
            if (strcmp(argv[i], "--socket") == 0)
                path = argv[i + 1];
            else if (strcmp(argv[i], "--http-token") == 0)
                token = argv[i + 1];
            else if (strcmp(argv[i], "--width") == 0)
                width = argv[i + 1];
            else if (strcmp(argv[i], "--height") == 0)
                height = argv[i + 1];
        }
    }
    if (path && token && width && height) {
        if (!strcmp(width, "640") && !strcmp(height, "400"))
            return run_session(path, token, CAMERA_SMALL_WIDTH, CAMERA_SMALL_HEIGHT);
        if (!strcmp(width, "1280") && !strcmp(height, "800"))
            return run_session(path, token, CAMERA_WIDTH, CAMERA_HEIGHT);
    }
    fputs("Usage: tidesense_record --session --socket PATH --http-token TOKEN --width 640 --height 400\n"
          "       tidesense_record --relay PATH\n", stderr);
    return 2;
}
