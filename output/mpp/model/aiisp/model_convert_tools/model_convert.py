#!/usr/bin/env python
# -*- coding: utf-8 -*-
# Copyright (c) 2026 HiSilicon (Shanghai) Technologies Co., Ltd.
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

import sys
import os
import argparse
import traceback
import datetime
import struct

if sys.version > '3':
    PY3 = True
else:
    PY3 = False


def parse():
    parser = argparse.ArgumentParser(usage="python model_convert.py [-h] -s size")
    parser.add_argument("-s", dest="size", default="1920x1080", type=str, help="trans resolution, (default:1920x1080)")
    return parser.parse_args()

def check_params(h, w, model_id, cfg_path, bin_path):
    if not os.path.exists(cfg_path):
        print("ERROR: input cfg_path[%s] error, not exist file!" % (cfg_path))
        return False
    if not os.path.exists(bin_path):
        print("ERROR: input bin_path[%s] error, not exist file!" % (bin_path))
        return False
    if h < 540 or h > 2160:
        print("ERROR: input h[%s] should be between [540,2160]!" % (h))
        return False
    if h % 8 != 0:
        print("ERROR: input h[%s] must be divisible by 8!" % (h))
        return False
    if model_id < 3 and (w < 960 or w > 2688):
        print("ERROR: input w[%s] should be between [960,2688]!" % (w))
        return False
    if model_id >= 3 and model_id <= 4 and (w <= 2688 or w > 3840):
        print("ERROR: input w[%s] should be between (2688,3840]!" % w)
        return False
    if h % 2 != 0 or w % 2 != 0:
        print("ERROR: input h[%s] w[%s] must be divisible by 2!" % (h, w))
        return False
    if model_id == 0 and w % 32 != 0:
        print("ERROR: input w[%s] must be divisible by 32, when pro model!" % (w))
        return False
    if (model_id >= 1 and model_id <= 4) and w % 32 != 0:
        print("ERROR: input w[%s] must be divisible by 32, when not pro model!" % (w))
        return False
    return True


def create_new_cfg(cfg_path, out_path, bin_path, rggb_h_pad, rggb_tile_w_pad, rggb_h, rggb_tile_w):
    src_img_h = rggb_h * 2
    src_img_w = rggb_tile_w * 2
    max_img_h = src_img_h + 6
    max_img_w = src_img_w + 6
    print(src_img_w, src_img_h)

    read_file = open(cfg_path, "r")
    with open("./tmp.cfg", "w") as write_file:
        for line in read_file.readlines():
            if "[input_shape]" in line:
                new_line = line.replace("inHPad", str(rggb_h_pad))
                new_line = new_line.replace("inWPad", str(rggb_tile_w_pad))
                new_line = new_line.replace("inH", str(rggb_h))
                new_line = new_line.replace("inW", str(rggb_tile_w))
                write_file.write(new_line)
            elif "[src_img_shape]" in line:
                new_line = line.replace("srcH", str(src_img_h))
                new_line = new_line.replace("srcW", str(src_img_w))
                write_file.write(new_line)
            elif "[input_max_shape_info]" in line:
                new_line = line.replace("maxH", str(max_img_h))
                new_line = new_line.replace("maxW", str(max_img_w))
                write_file.write(new_line)
            elif "[output]" in line and out_path != "":
                new_line = line.replace("OUT_PATH", out_path)
                write_file.write(new_line)
            elif "[caffemodel_file]" in line:
                new_line = line.replace("BIN_PATH", bin_path)
                write_file.write(new_line)
            else:
                write_file.write(line)
    read_file.close()


def create_om(h, w, model_id, out_path, cfg_path, bin_path):
    """create om

    :param h: int: input h size
    :param w: int: input w size
    :param type: int: 0: 5fps,
    :                 1: 12fps low iso,                       2: 12fps high iso,
    :                 3: 12fps low iso larger than 1520*2688, 4: 12fps high iso larger than 1530*2688
    :                 5: 12fps low iso tile 5,                6: 12fps high iso tile5
    :param out_path: str: output file path
    :param cfg_path: str: cfg file path
    :param bin_path: str: bin file path
    :return: int: 0 success, -1 error
    """
    print(bin_path)
    if not check_params(h, w, model_id, cfg_path, bin_path):
        return -1

    rggb_h = int(h / 2)
    rggb_w = int(w / 2)

    if model_id == 0:
        tile_w_num = 4
        rggb_h_pad = rggb_h
        rggb_tile_w = int(rggb_w / tile_w_num) + 32
        rggb_tile_w_pad = rggb_tile_w
    elif model_id == 1 or model_id == 2:
        tile_w_num = 2
        rggb_h_pad = rggb_h + 3
        rggb_tile_w = int(rggb_w / tile_w_num) + 32
        rggb_tile_w_pad = rggb_tile_w + 3
    elif model_id == 3 or model_id == 4:
        tile_w_num = 4
        rggb_h_pad = rggb_h + 3
        rggb_tile_w = int(rggb_w / tile_w_num) + 32
        rggb_tile_w_pad = rggb_tile_w + 3
    elif model_id == 5 or model_id == 6:
        tile_w_num = 5
        rggb_h_pad = rggb_h + 3
        rggb_tile_w = int(rggb_w / tile_w_num) + 64 # split is 5, the overlap need 128, otherwise, the will be vertical bars where the blocks are divided. 
        rggb_tile_w_pad = rggb_tile_w + 3

    create_new_cfg(cfg_path, out_path, bin_path, rggb_h_pad, rggb_tile_w_pad, rggb_h, rggb_tile_w)
    os.system("atc ./tmp.cfg")

    return 0

def load_timestamp(txt_path):
    with open(txt_path, "r") as fp:
        timestamp = fp.readline().strip()
    return timestamp

def convert_all_model(width, height):
    aibnr_5fps_model_cvt_params = dict(
        model_id = 0,
        model_dir_name = "aibnr_pro",
        in_bin = "./aibnr_pro/aibnr_pro.bin"
    )
    aibnr_12fps_lowiso_model_cvt_params = dict(
        model_id = 1,
        model_dir_name = "aibnr"
    )
    aibnr_12fps_highiso_model_cvt_params = dict(
        model_id = 2,
        model_dir_name = "aibnr_high_iso"
    )
    aibnr_12fps_lowiso_lres_model_cvt_params = dict( # 12fps low iso model for large resolution
        model_id = 3,
        model_dir_name = "aibnr_2688_to_3840"
    )
    aibnr_12fps_high_iso_lres_model_cvt_params = dict( # 12fps high iso model for large resolution
        model_id = 4,
        model_dir_name = "aibnr_high_iso_2688_to_3840"
    )
    aibnr_12fps_lowiso_tile5_model_cvt_params = dict( # 12fps low iso model for tile5
        model_id = 5,
        model_dir_name = "aibnr_low_buf"
    )
    aibnr_12fps_highiso_tile5_model_cvt_params = dict( # 12fps high iso model for tile5
        model_id = 6,
        model_dir_name = "aibnr_high_iso_low_buf"
    )
    if width > 2688:
        model_cvt_params = (
            aibnr_12fps_lowiso_lres_model_cvt_params,
            aibnr_12fps_high_iso_lres_model_cvt_params
        )
    else:
        model_cvt_params = (
            aibnr_5fps_model_cvt_params,
            aibnr_12fps_lowiso_model_cvt_params,
            aibnr_12fps_highiso_model_cvt_params,
			aibnr_12fps_highiso_tile5_model_cvt_params,
			aibnr_12fps_lowiso_tile5_model_cvt_params,
        )
    
    ret = -1;
    for model_cvt_param in model_cvt_params:
        ##################### set params #####################
        model_id = model_cvt_param["model_id"]
        if (model_id == 5 or model_id == 6) and (width != 2560 or height != 1440) and (width != 2304 or height != 1296):
            continue

        model_dir_name = model_cvt_param["model_dir_name"]
        om_output_dir = os.path.join("./", model_dir_name)

        file_path_template = os.path.join("./", model_dir_name, model_dir_name + "{:s}")
        in_bin = file_path_template.format(".bin")
        in_cfg = file_path_template.format(".cfg")
        timestamp_txt = file_path_template.format(".txt")

        is_pro_model = True if model_cvt_param["model_id"] == 0 else False
        ##################### set params #####################

        # compile om
        print("===> compile om...")
        if create_om(height, width, model_id, os.path.join(om_output_dir, "inst"), in_cfg, in_bin) == 0:
            ret = 0
            print("===> package bin...")
            # package bin
            if model_id == 2 or model_id == 4 or model_id == 6:
               is_highiso_model = True
            else:
               is_highiso_model = False
            timestamp = load_timestamp(timestamp_txt)
            pack_model(om_output_dir, (width, height), is_highiso_model, is_pro_model, timestamp, model_id)

            os.remove(os.path.join(om_output_dir, "inst.om"))
            os.remove(os.path.join(om_output_dir, "mapper_debug.log"))
            os.remove("./tmp.cfg")
			
    return ret

def pack_model(bin_dir, resolution, is_highiso_model=False, is_pro_model=False, time_stamp=None, model_id=0):
    """
        resolution: (width, height)
    """
    width, height = resolution

    current_date = datetime.datetime.now()
    year = current_date.year
    month = current_date.month
    day = current_date.day
    time_str = time_stamp if time_stamp is not None else str(year * 10000 + month * 100 + day)
    if is_pro_model:
        model_name = 'aibnr_pro_' + time_str
    elif is_highiso_model:
        model_name = 'aibnr_highiso_' + time_str
        if model_id == 6:
            model_name = 'aibnr_highiso_lowbuf_' + time_str
    else:
        model_name = 'aibnr_' + time_str
        if model_id == 5:
            model_name = 'aibnr_lowbuf_' + time_str


    model_date_ID = 2022051001
    model_ver = 1
    model_num = 1 # bin num
    head_len = 64 + model_num * 16
    model_reserve = 0
    model_reserve0 = 1 # store aibnr model version      2688 * 1520 1520 /2 +3 = 760 +3 = 763 //2 = 382
    if is_pro_model:
        split_width = [width//4] # 4 block
    elif model_id == 5 or model_id == 6:
        split_width = [width//5] # 5 block
    elif 2688 < width <= 3840:
        split_width = [width//4]
    elif width <= 2688:
        split_width = [width//2]
    else:
        raise  RuntimeError("Unsupported resolution!")
    type  = [0, 0, 0] # 0-aibnr 1-aidrc 2-aidm 3-ai3dnr 2880 * 1620 1620 /2 +4 = 810 +4 = 814 //2  = 407
    #om_or_pb  = [1, 1, 1] # 0-om\offline  1-pb\online
    if model_id != 5 and model_id != 6:
        om_or_pb  = [0b00, 0b00, 0b00] # low bit: 0-om\offline  1-pb\online   High bit: 1:128 overlap 0:64 overlap
    else:
        om_or_pb  = [0b10, 0b10, 0b10] # low bit: 0-om\offline  1-pb\online   High bit: 1:128 overlap 0:64 overlap
    flag  = [1, 1, 2] # linear/wdr/snap flag
    cnt  = [0, 1, 2] # model cnt id
    # iso value=[100, 200, 400, 800, 1600, 3200, 6400, 12800, 25600, 51200, 102400, 204800, 409600, 819200, 1638400, 3276800]
    #       0~12800 12800~25600
    #iso_table = [0X7F, 0X80, 0X100, 0X200, 0XFC00, 0XFFFF] #
    iso_table = [0XFFFF]
    path = bin_dir
    out_path = bin_dir
    print(path)
    linear_bin_0 = os.path.join(path, 'inst.om')

    name = [linear_bin_0]
    if is_pro_model:
        out_bin = os.path.join(out_path, 'aibnr_model_{:d}x{:d}_pro.bin'.format(width, height))
    elif is_highiso_model:
        out_bin = os.path.join(out_path, 'aibnr_model_{:d}x{:d}_high_iso.bin'.format(width, height))
        if model_id == 6:
            out_bin = os.path.join(out_path, 'aibnr_model_{:d}x{:d}_high_iso_low_buf.bin'.format(width, height))
    else:
        out_bin = os.path.join(out_path, 'aibnr_model_{:d}x{:d}.bin'.format(width, height))
        if model_id == 5:
            out_bin = os.path.join(out_path, 'aibnr_model_{:d}x{:d}_low_buf.bin'.format(width, height))

    out = open(out_bin, 'wb+')
    out.write(struct.pack('I',model_date_ID))
    out.write(struct.pack('I',model_ver))
    out.write(struct.pack('I',model_num))
    out.write(struct.pack('I',head_len))

    length = len(model_name)
    print("length=%d" %(length))
    if length >= 32:
        raise('error: model name is too long !')

    if PY3:
        encoded_model_name = bytes(model_name, "utf-8")
        out.write(struct.pack(str(len(encoded_model_name))+ 's', encoded_model_name))
    else:
        out.write("%s" %(model_name))

    for i in range(32 - length):
        if PY3:
            encoded_zero = bytes('\0', "utf-8")
            out.write(struct.pack(str(len(encoded_zero)) + 's', encoded_zero))
        else:
            out.write(struct.pack('s', '\0'))


    out.write(struct.pack('I',model_reserve0))
    out.write(struct.pack('I',model_reserve))
    out.write(struct.pack('I',model_reserve))
    out.write(struct.pack('I',model_reserve))
    print("model_name=",model_name)
    print("model_date_ID=%d" %(model_date_ID))
    print("model_ver=%d" %(model_ver))
    print("model_num=%d" %(model_num))
    print("head_len=%d" %(head_len))
    print("split_width[0]=%d" %(split_width[0]))

    offset = 0
    for i in range(model_num):
        #out.write(struct.pack('I',iso_table[i]))
        out.write(struct.pack('H',iso_table[i]))
        out.write(struct.pack('H',split_width[i]))
        out.write(struct.pack('b',type[i]))
        out.write(struct.pack('b',om_or_pb[i]))	# 0: om  1:pb
        out.write(struct.pack('b',flag[i]))
        out.write(struct.pack('b',cnt[i]))
        add_start = head_len + offset
        print(i)
        print(om_or_pb[i])
        print("offset=%d" %(offset))
        print("add_start=%d" %(add_start))
        out.write(struct.pack('I',add_start))
        size = os.path.getsize(name[i])
        out.write(struct.pack('I',size))
        offset = offset + size
        print("size=%d" %(size))
        print("offset=%d" %(offset))
    for i in range(model_num):
        model = open(name[i], 'rb+')
        data = model.read()
        out.write(data)
        model.close()
    out.close()

def main(args):
    try:
        width = int(args.size.split("x")[0])
        height = int(args.size.split("x")[1])

        if convert_all_model(width, height) == -1:
            print("convert {} models failed".format(args.size))
            sys.exit(1)
        print("===> convert model ok.")

    except Exception as e:
        print("Something error")
        print(traceback.format_exc())
        sys.exit(1)
    finally:
        print("Convert Model End")

if __name__=='__main__':
    args = parse()
    main(args)
