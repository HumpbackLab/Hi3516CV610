#!/usr/bin/env python3
# -*- coding: utf-8 -*-

# Copyright (c) 2026 HiSilicon (Shanghai) Technologies Co., Ltd.
#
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
"""
xlsm to Binary Converter

This module provides functionality to convert xlsm files to binary format
according to specific rules defined for register configuration.
"""

import os
import sys
import struct
import argparse
import logging
from datetime import datetime
from openpyxl import load_workbook
from typing import Optional, Tuple, List, Dict, Any

# Constants for sheet structure
HEADER_ROW = 1
BASE_ADDRESS_ROW = 2
PRIORITY_ROW = 3
DATA_START_ROW = 7

# Column indices
COL_MODULE_NAME = 1
COL_BASE_ADDRESS = 2
COL_OFFSET = 2
COL_VALUE = 3
COL_DELAY = 4
COL_ACCESS_TYPE = 5
COL_BIT_WIDTH = 6
COL_BIT_START = 7
COL_REG_ATTR = 8

# Register attr encoding (matches init_regs.c)
W_WHETHER_WRITE = 1 << 0
W_WHETHER_PM = 1 << 1
W_WHETHER_BOOT_NORMAL = 1 << 2
W_BIT_OFFSET = 3
W_REG_BIT_OFFSET = 11

R_WHETHER_READ = 1 << 16
R_WHETHER_PM_READ = 1 << 17
R_WHETHER_BOOT_NORMAL_READ = 1 << 18
R_BIT_OFFSET = 19
R_REG_BIT_OFFSET = 27

# Binary format sizes
ADDR_SIZE = 4
VALUE_SIZE = 4
DELAY_SIZE = 4
REG_ATTR_SIZE = 4

# Header sizes
HEADER_SIZE = 184
MAGIC_SIZE = 8
VERSION_SIZE = 16
TIMESTAMP_SIZE = 32
FILENAME_SIZE = 128

# Footer padding
FOOTER_PADDING = 16

# Configure logging
logging.basicConfig(
    level=logging.INFO,
    format='%(message)s'
)
logger = logging.getLogger(__name__)


def parse_int_value(value: Any, allow_none: bool = False) -> Optional[int]:
    """
    Parse a value to integer, supporting hex format.

    Args:
        value: The value to parse (can be string, int, or None)
        allow_none: If True, return None for None values; otherwise raise error

    Returns:
        int or None: Parsed integer value

    Raises:
        ValueError: If value cannot be parsed as integer
    """
    if value is None:
        if allow_none:
            return None
        raise ValueError("Cannot parse None value")

    # Handle string values
    if isinstance(value, str):
        value = value.strip()
        if not value:
            if allow_none:
                return None
            raise ValueError("Empty string value")
        # Handle hex format (only with 0x or 0X prefix)
        if value.startswith(('0x', '0X')):
            return int(value, 16)
        else:
            return int(value)
    else:
        return int(value)


def convert_value_to_binary(value: Any, size: int = 4) -> bytes:
    """
    Convert a value to binary in little-endian format.

    Args:
        value: The value to convert (can be string, int, or hex string)
        size: Number of bytes (default: 4)

    Returns:
        bytes: Binary representation in little-endian format
    """
    if value is None:
        return b'\x00' * size

    try:
        num = parse_int_value(value)
        if num is None:
            return b'\x00' * size
    except ValueError:
        return b'\x00' * size

    # Pack as little-endian unsigned integer
    if size == 4:
        return struct.pack('<I', num)
    elif size == 2:
        return struct.pack('<H', num)
    elif size == 1:
        return struct.pack('<B', num)
    else:
        raise ValueError(f"Unsupported size: {size}")


def parse_magic_number(magic_str: Optional[str]) -> bytes:
    """
    Parse magic number from string.

    Args:
        magic_str: Magic number string (e.g., "3a4b5c6d" or "0x3a4b5c6d")

    Returns:
        bytes: 8-byte magic number in little-endian format
    """
    if magic_str is None:
        return b'\x00' * MAGIC_SIZE

    magic_str = magic_str.strip()

    # Handle hex format (with or without 0x prefix)
    if magic_str.startswith(('0x', '0X')):
        magic_value = int(magic_str, 16)
    else:
        # Assume plain hex string for magic number
        magic_value = int(magic_str, 16)

    # Pack as 8-byte little-endian
    return struct.pack('<Q', magic_value)


def extract_version_from_main_sheet(wb) -> str:
    """
    Extract version number from the "main" sheet.

    Args:
        wb: openpyxl workbook object

    Returns:
        str: Version string (e.g., "V1.0"), or empty string if not found
    """
    if 'main' not in wb.sheetnames:
        return ""

    main_sheet = wb['main']

    # Search for "Project Version" in the sheet
    for row in main_sheet.iter_rows():
        for cell in row:
            if cell.value == "Project Version":
                # Get the value from the next cell in the same row
                version_cell = main_sheet.cell(row=cell.row, column=cell.column + 1)
                if version_cell.value:
                    return str(version_cell.value).strip()

    return ""


def validate_sheet(sheet, debug: bool = False) -> Tuple[bool, Optional[int], Optional[int], str]:
    """
    Validate if a sheet meets the conversion criteria.

    Args:
        sheet: openpyxl worksheet object
        debug: If True, print debug information about validation

    Returns:
        tuple: (is_valid, priority, base_address, reason) where is_valid is bool,
               priority is int or None, base_address is int or None, and reason is a string explaining why
    """
    # Check first row first column is "Module Name"
    module_name_cell = sheet.cell(row=HEADER_ROW, column=COL_MODULE_NAME).value
    if module_name_cell != "Module Name":
        if debug:
            logger.info(f"  [SKIP] Sheet '{sheet.title}': First cell is '{module_name_cell}', expected 'Module Name'")
        return False, None, None, f"First cell is not 'Module Name'"

    # Check second row first column is "Base Address"
    base_address_cell = sheet.cell(row=BASE_ADDRESS_ROW, column=COL_MODULE_NAME).value
    if base_address_cell != "Base Address":
        if debug:
            logger.info(f"  [SKIP] Sheet '{sheet.title}': Base Address cell is '{base_address_cell}', expected 'Base Address'")
        return False, None, None, f"Base Address cell is not 'Base Address'"

    # Extract base address value
    base_address_value = sheet.cell(row=BASE_ADDRESS_ROW, column=COL_BASE_ADDRESS).value
    if base_address_value is None:
        if debug:
            logger.info(f"  [SKIP] Sheet '{sheet.title}': Base Address value is None")
        return False, None, None, f"Base Address value is None"

    try:
        base_address = parse_int_value(base_address_value)
    except ValueError as e:
        if debug:
            logger.info(f"  [SKIP] Sheet '{sheet.title}': Base Address value '{base_address_value}' (type: {type(base_address_value).__name__}) is not a valid integer: {e}")
        return False, None, None, f"Base Address value '{base_address_value}' is not a valid integer"

    # Check third row first column is "Priority"
    priority_cell = sheet.cell(row=PRIORITY_ROW, column=COL_MODULE_NAME).value
    if priority_cell != "Priority":
        if debug:
            logger.info(f"  [SKIP] Sheet '{sheet.title}': Priority cell is '{priority_cell}', expected 'Priority'")
        return False, None, None, f"Priority cell is not 'Priority'"

    # Extract priority value
    priority_value = sheet.cell(row=PRIORITY_ROW, column=COL_BASE_ADDRESS).value
    if priority_value is None:
        if debug:
            logger.info(f"  [SKIP] Sheet '{sheet.title}': Priority value is None")
        return False, None, None, f"Priority value is None"

    try:
        priority = parse_int_value(priority_value)
    except ValueError as e:
        if debug:
            logger.info(f"  [SKIP] Sheet '{sheet.title}': Priority value '{priority_value}' is not a valid integer")
        return False, None, None, f"Priority value is not a valid integer"

    if debug:
        logger.info(f"  [OK] Sheet '{sheet.title}': Priority={priority}, Base Address=0x{base_address:X}")

    return True, priority, base_address, "Valid"


def compute_attr_from_columns(access_type: Any, bit_width: Any, bit_start: Any) -> Optional[int]:
    """
    Compute register attr value from columns 5-7 (access type, bit width, bit start).
    Falls back to None if columns are missing or unparseable.
    """
    if access_type is None:
        return None
    try:
        atype = str(access_type).strip().lower()
        bw = int(str(bit_width).strip())
        bs = int(str(bit_start).strip())
    except (ValueError, TypeError, AttributeError):
        return None

    if atype == 'write':
        attr = W_WHETHER_WRITE | W_WHETHER_BOOT_NORMAL
        attr |= (bw << W_BIT_OFFSET)
        attr |= (bs << W_REG_BIT_OFFSET)
        return attr
    elif atype == 'read':
        attr = R_WHETHER_READ | R_WHETHER_BOOT_NORMAL_READ
        attr |= (bw << R_BIT_OFFSET)
        attr |= (bs << R_REG_BIT_OFFSET)
        return attr
    return None


def convert_sheet_to_binary(sheet, base_address: int, sheet_name: str = "") -> bytes:
    """
    Convert a single sheet's data to binary format.

    Args:
        sheet: openpyxl worksheet object
        base_address: Base address to add to each offset address
        sheet_name: Sheet name for warning messages

    Returns:
        bytes: Binary representation of the sheet data
    """
    binary_data = bytearray()

    # Start from DATA_START_ROW
    row = DATA_START_ROW
    while True:
        # Read register entry columns
        offset = sheet.cell(row=row, column=COL_OFFSET).value
        value = sheet.cell(row=row, column=COL_VALUE).value
        delay = sheet.cell(row=row, column=COL_DELAY).value
        access_type = sheet.cell(row=row, column=COL_ACCESS_TYPE).value
        bit_width = sheet.cell(row=row, column=COL_BIT_WIDTH).value
        bit_start = sheet.cell(row=row, column=COL_BIT_START).value
        reg_attr = sheet.cell(row=row, column=COL_REG_ATTR).value

        # If all values are None, we've reached the end
        if offset is None and value is None and delay is None and reg_attr is None:
            break

        # Compute attr from columns 5-7; fall back to column 8 if computation fails
        raw_col8 = reg_attr
        computed_attr = compute_attr_from_columns(access_type, bit_width, bit_start)
        if computed_attr is not None:
            reg_attr = str(computed_attr)
            # Warn if column 8 exists and conflicts with computed value
            if raw_col8 is not None:
                try:
                    raw_attr_val = int(str(raw_col8).strip(), 16)
                    if raw_attr_val != computed_attr:
                        logger.warning(
                            f"  [WARN] {sheet_name} row {row}: col8 attr=0x{raw_attr_val:08x} "
                            f"differs from computed 0x{computed_attr:08x} (type={access_type}, "
                            f"width={bit_width}, start={bit_start}). Using computed value."
                        )
                except (ValueError, TypeError, AttributeError):
                    pass

        # Convert offset to integer and add base_address
        try:
            offset_val = parse_int_value(offset, allow_none=True)
            final_address = (offset_val + base_address) if offset_val is not None else base_address
        except (ValueError, TypeError):
            final_address = base_address

        # Convert each value to 4-byte binary
        binary_data.extend(convert_value_to_binary(final_address, ADDR_SIZE))
        binary_data.extend(convert_value_to_binary(value, VALUE_SIZE))
        binary_data.extend(convert_value_to_binary(delay, DELAY_SIZE))
        binary_data.extend(convert_value_to_binary(reg_attr, REG_ATTR_SIZE))

        row += 1

    return bytes(binary_data)


def generate_file_header(xlsm_filename_with_ext: str, magic_number: bytes, version: str) -> bytes:
    """
    Generate the file header.

    Structure:
    - MAGIC_SIZE bytes: magic number (from -magic parameter, or all zeros if not specified)
    - VERSION_SIZE bytes: xlsm version (from "main" sheet, "Project Version" cell)
    - TIMESTAMP_SIZE bytes: timestamp (format: YYYY/MM/DD HH:MM:SS)
    - FILENAME_SIZE bytes: filename with .xlsm extension (padded with zeros)

    Args:
        xlsm_filename_with_ext: The xlsm filename with extension (e.g., "file.xlsm")
        magic_number: 8-byte magic number
        version: Version string (e.g., "V1.0")

    Returns:
        bytes: file header
    """
    # Part 1: magic number
    part1 = magic_number

    # Part 2: version
    version_bytes = version.encode('utf-8')
    if len(version_bytes) > VERSION_SIZE:
        part2 = version_bytes[:VERSION_SIZE]
    else:
        part2 = version_bytes + b'\x00' * (VERSION_SIZE - len(version_bytes))

    # Part 3: timestamp
    timestamp = datetime.now().strftime("%Y/%m/%d %H:%M:%S")
    timestamp_bytes = timestamp.encode('utf-8')
    if len(timestamp_bytes) > TIMESTAMP_SIZE:
        part3 = timestamp_bytes[:TIMESTAMP_SIZE]
    else:
        part3 = timestamp_bytes + b'\x00' * (TIMESTAMP_SIZE - len(timestamp_bytes))

    # Part 4: filename with extension
    filename_bytes = xlsm_filename_with_ext.encode('utf-8')
    if len(filename_bytes) > FILENAME_SIZE:
        part4 = filename_bytes[:FILENAME_SIZE]
    else:
        part4 = filename_bytes + b'\x00' * (FILENAME_SIZE - len(filename_bytes))

    # Combine all parts
    header = part1 + part2 + part3 + part4

    return header


def convert_xlsm_to_bin(xlsm_path: str, output_path: str, magic_number: bytes, debug: bool = False) -> Dict[str, Any]:
    """
    Convert xlsm file to binary format.

    Args:
        xlsm_path: Path to the input xlsm file
        output_path: Path to the output binary file
        magic_number: 8-byte magic number
        debug: If True, print debug information

    Returns:
        dict: Statistics about the conversion
    """
    # Load the xlsm file
    wb = load_workbook(xlsm_path, read_only=True, data_only=True)

    try:
        # Extract filename with extension
        xlsm_filename_with_ext = os.path.basename(xlsm_path)

        # Extract version from "main" sheet
        version = extract_version_from_main_sheet(wb)
        if debug:
            logger.info(f"Version extracted from 'main' sheet: {version}")

        # Generate file header
        header = generate_file_header(xlsm_filename_with_ext, magic_number, version)

        if debug:
            logger.info(f"\n=== Sheet Validation ===")
            logger.info(f"Total sheets in workbook: {len(wb.sheetnames)}")

        # Validate and collect sheets with their priorities
        valid_sheets = []
        invalid_sheets = []
        for sheet_name in wb.sheetnames:
            sheet = wb[sheet_name]
            is_valid, priority, base_address, reason = validate_sheet(sheet, debug=debug)
            if is_valid:
                valid_sheets.append((priority, sheet_name, sheet, base_address))
            else:
                invalid_sheets.append((sheet_name, reason))

        # Sort sheets by priority (ascending)
        valid_sheets.sort(key=lambda x: x[0])

        if debug:
            logger.info(f"\n=== Validation Summary ===")
            logger.info(f"Valid sheets: {len(valid_sheets)}")
            logger.info(f"Invalid sheets: {len(invalid_sheets)}")
            if invalid_sheets:
                logger.info(f"\nInvalid sheets details:")
                for sheet_name, reason in invalid_sheets:
                    logger.info(f"  - {sheet_name}: {reason}")

        # Convert each sheet to binary
        binary_data = bytearray(header)
        for priority, sheet_name, sheet, base_address in valid_sheets:
            sheet_binary = convert_sheet_to_binary(sheet, base_address, sheet_name)
            binary_data.extend(sheet_binary)

        # Add footer padding
        binary_data.extend(b'\x00' * FOOTER_PADDING)

        # Write to output file
        with open(output_path, 'wb') as f:
            f.write(binary_data)

        # Return statistics
        return {
            'total_sheets': len(wb.sheetnames),
            'valid_sheets': len(valid_sheets),
            'invalid_sheets': len(invalid_sheets),
            'output_size': len(binary_data),
            'sheets_processed': [name for _, name, _, _ in valid_sheets],
            'invalid_sheets_list': invalid_sheets,
            'version': version
        }
    finally:
        wb.close()


def main():
    """Main entry point for the xlsm to binary converter."""
    parser = argparse.ArgumentParser(
        description='Convert xlsm file to binary format for register configuration'
    )
    parser.add_argument(
        'input_file',
        help='Path to the input xlsm file'
    )
    parser.add_argument(
        'output_file',
        nargs='?',
        help='Path to the output binary file (default: input_file.bin)'
    )
    parser.add_argument(
        '--debug',
        action='store_true',
        help='Enable debug output to see sheet validation details'
    )
    parser.add_argument(
        '-magic',
        dest='magic',
        help='Magic number (hex format, e.g., 3a4b5c6d or 0x3a4b5c6d)'
    )

    args = parser.parse_args()

    # Check if input file exists
    if not os.path.exists(args.input_file):
        logger.error(f"Input file '{args.input_file}' not found.")
        sys.exit(1)

    # Determine output file path
    if args.output_file is None:
        output_path = os.path.splitext(args.input_file)[0] + '.bin'
    else:
        output_path = args.output_file

    # Parse magic number
    magic_number = parse_magic_number(args.magic)

    # Perform conversion
    try:
        stats = convert_xlsm_to_bin(args.input_file, output_path, magic_number, debug=args.debug)

        # Print success message and statistics
        logger.info(f"\nConversion completed successfully!")
        logger.info(f"  Input file:  {args.input_file}")
        logger.info(f"  Output file: {output_path}")
        logger.info(f"  Total sheets: {stats['total_sheets']}")
        logger.info(f"  Valid sheets: {stats['valid_sheets']}")
        logger.info(f"  Invalid sheets: {stats['invalid_sheets']}")
        logger.info(f"  Output size:  {stats['output_size']} bytes")
        logger.info(f"  Version:      {stats['version']}")
        if stats['sheets_processed']:
            logger.info(f"\nSheets processed (in order):")
            for i, sheet_name in enumerate(stats['sheets_processed'], 1):
                logger.info(f"  {i}. {sheet_name}")

    except Exception as e:
        logger.error(f"Error during conversion: {e}")
        import traceback
        traceback.print_exc()
        sys.exit(1)


if __name__ == "__main__":
    main()
