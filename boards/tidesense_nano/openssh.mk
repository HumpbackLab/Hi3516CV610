OPENSSH_VERSION := 10.6p2
OPENSSH_SHA256 := 9ae44872090cf2f06b3cf9ff147e7f16f309671340763ed2f99248398ae29d5b
OPENSSH_WORK := .build/openssh
OPENSSH_ARCHIVE := $(OPENSSH_WORK)/openssh-$(OPENSSH_VERSION).tar.gz
OPENSSH_URL := https://cdn.openbsd.org/pub/OpenBSD/OpenSSH/portable/$(notdir $(OPENSSH_ARCHIVE))
LIB_TYPE ?= musl
OSDRV_CROSS ?= arm-v01c02-linux-$(if $(filter glibc,$(LIB_TYPE)),gnueabi,musleabi)
OPENSSH_SOURCE := $(OPENSSH_WORK)/$(OSDRV_CROSS)/openssh-$(OPENSSH_VERSION)
ROOTFS_STAGE := rootfs_scripts/rootfs_base
TIDESENSE_ROOT_PASSWORD_HASH := $$6$$GX78p9RLX9ZRrzG3$$8GGcr8B.5moUCn9SvsWabEYyLN.ili6hznbxKPWCcB5OLPF.Y7zin78o.UqB53YyFSP/ejPzvIYGbwqXzpGDV0

.PHONY: prepare_sshd

$(OPENSSH_ARCHIVE):
	mkdir -p "$(OPENSSH_WORK)"
	curl --fail --silent --show-error --location --retry 3 --output "$@.tmp" "$(OPENSSH_URL)"
	printf '%s  %s\n' '$(OPENSSH_SHA256)' "$@.tmp" | sha256sum --check
	mv "$@.tmp" "$@"

$(OPENSSH_SOURCE)/.configured: $(OPENSSH_ARCHIVE) openssh.mk
	mkdir -p "$(dir $(OPENSSH_SOURCE))"
	tar -xzf "$(OPENSSH_ARCHIVE)" -C "$(dir $(OPENSSH_SOURCE))"
	cd "$(OPENSSH_SOURCE)" && CC="$(OSDRV_CROSS)-gcc" CFLAGS=-Os ./configure \
	    --build="$$(./config.guess)" --host="$(OSDRV_CROSS)" --prefix=/usr \
	    --sysconfdir=/etc/ssh --with-pid-dir=/run --with-privsep-path=/var/empty \
	    --without-openssl --without-zlib --disable-pkcs11 --disable-security-key
	+$(MAKE) -C "$(OPENSSH_SOURCE)" clean
	# The SDK musl toolchain ships a separate PIC libcrypt for PIE executables.
	crypt_pic=$$("$(OSDRV_CROSS)-gcc" -print-file-name=libcrypt_pic.a); \
	    if [ -f "$$crypt_pic" ]; then ln -sfn "$$crypt_pic" "$(OPENSSH_SOURCE)/libcrypt.a"; fi
	touch "$@"

prepare_sshd: prepare_assets $(OPENSSH_SOURCE)/.configured
	+$(MAKE) -C "$(OPENSSH_SOURCE)" sshd sshd-auth sshd-session ssh-keygen
	install -d -m 0755 "$(ROOTFS_STAGE)/usr/libexec" "$(ROOTFS_STAGE)/var/empty"
	install -s --strip-program="$(OSDRV_CROSS)-strip" -D -m 0755 "$(OPENSSH_SOURCE)/sshd" "$(ROOTFS_STAGE)/usr/sbin/sshd"
	install -s --strip-program="$(OSDRV_CROSS)-strip" -D -m 0755 "$(OPENSSH_SOURCE)/ssh-keygen" "$(ROOTFS_STAGE)/usr/bin/ssh-keygen"
	install -s --strip-program="$(OSDRV_CROSS)-strip" -m 0755 "$(OPENSSH_SOURCE)/sshd-auth" "$(OPENSSH_SOURCE)/sshd-session" "$(ROOTFS_STAGE)/usr/libexec/"
	install -D -m 0644 "$(OPENSSH_SOURCE)/LICENCE" "$(ROOTFS_STAGE)/usr/share/licenses/openssh/LICENCE"
	install -D -m 0644 rootfs_overlay/etc/ssh/sshd_config "$(ROOTFS_STAGE)/etc/ssh/sshd_config"
	install -m 0755 rootfs_overlay/etc/init.d/S92sshd "$(ROOTFS_STAGE)/etc/init.d/S92sshd"
	rm -f "$(ROOTFS_STAGE)/root/.ssh/authorized_keys"
	@sed -i 's|^root:[^:]*:|root:$(TIDESENSE_ROOT_PASSWORD_HASH):|' "$(ROOTFS_STAGE)/etc/shadow"
	printf '%s\n' 'sshd:x:74:74:OpenSSH privilege separation:/var/empty:/bin/false' >> "$(ROOTFS_STAGE)/etc/passwd"
	printf '%s\n' 'sshd:x:74:' >> "$(ROOTFS_STAGE)/etc/group"
	printf '%s\n' 'sshd:!:0:0:99999:7:::' >> "$(ROOTFS_STAGE)/etc/shadow"
