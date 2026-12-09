# CRC32

A C utility for calculating CRC32 checksums of files using `mmap()`.

Supports files larger than available RAM without repeated `read()` calls. No third-party libraries are required.

## Build

```bash
make
```

## Usage

```bash
./crc32 <file>
```

## Testing

```bash
make test
make test-large
```

## Large File Test

| Parameter | Result |
|---|---|
| File size | 5 GiB |
| Available RAM | 4 GiB |
| Peak RSS | 3.14 GiB |
| Execution time | 124.56 s |
| CRC32 | `193838C3` |
| Exit status | 0 |

## Clean

```bash
make clean
```

## Environment

- Ubuntu 24.04 LTS (WSL)
- GCC 13.3.0
- GNU Make 4.3
- C11
