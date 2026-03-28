#!/bin/bash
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

import os
import oem_main

SCRIPT_DIR = os.path.dirname(__file__)
SCRIPT_DIR = SCRIPT_DIR if len(SCRIPT_DIR) != 0 else '.'
WORK_DIR = os.path.abspath('%s/..' % SCRIPT_DIR)

key_list = [
        ["REE_root", "REE_root_private_key", "REE_root_pub_key"],
        ["TEE_root", "TEE_root_private_key", "TEE_root_pub_key"],
        ["GSL_external", "GSL_external_private_key", "GSL_external_public_key"],
        ["uboot_external", "uboot_external_private_key", "uboot_external_public_key"],
        ["TEEOS_external", "TEEOS_external_private_key", "TEEOS_external_public_key"]
        ]

config_file = "./oem/quick_build_tee_config.json"
keys_dir = "pub_private_key"

from public_and_private_keys import pair_of_public_and_private_keys

def find_or_gen_tee_key():
    for key_name, priv_key, pub_key in key_list:
        if pair_of_public_and_private_keys(key_name,
                                           priv_key,
                                           pub_key,
                                           config_file).exist_or_gen() != True:
            return False

if __name__ == "__main__":
    os.chdir(WORK_DIR)
    if not os.path.exists(keys_dir):
        os.mkdir(keys_dir)
    find_or_gen_tee_key()
    oem_main.main(['', 'build', config_file])
