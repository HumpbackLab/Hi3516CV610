# mkubiimg.sh - UBIFS Image Maker

The `mkubiimg.sh` tool is specialized for making UBIFS images.

## Usage

```shell
mkubiimg.sh <Chip> <Pagesize> <Blocksize> <Dir> <Size> <Tool_Path> [Res]
```

| Argument | Description |
|----------|-------------|
| `Chip` | Chip name |
| `Pagesize` | NAND page size: `2k` / `4k` / `8k` |
| `Blocksize` | NAND block size: `128k` / `256k` / `1M` |
| `Dir` | The directory you want to make ubifs |
| `Size` | This ubifs partition size in NAND, e.g. `48M`, `50M` |
| `Tool_Path` | The path of `mkfs.ubifs` and `ubinize` |
| `Res` | Reserve ubiimg and ubifs both: `1` = Yes, `0` = No (default) |

## Example

```shell
mkubiimg.sh hi35xx 2k 128k bsp/pub/rootfs 50M bsp/pub/bin/pc 0
```

## Output Components

Three kinds of components would be made by `mkubiimg.sh`:

- **`.ubiimg`**: The middleware image. Cannot be burned to the SPI NAND flash immediately, but can be updated to MTD partition by `ubiupdatevol` tool.
- **`.ubicfg`**: The configuration file used to convert `.ubiimg` into `.ubifs`.
- **`.ubifs`**: The target image. Burns to NAND flash immediately. Converted from `.ubiimg` by the `ubinize` tool.

## Notes

While making a UBIFS image, you need to specify its LEB:

- `LEB = blocksize - pagesize * 2` if NAND flash has **no** subpage
- `LEB = blocksize - pagesize` if NAND flash has subpage

> **Catch:** All NAND flashes in "Flash Compatibility List" have **no** subpage.
