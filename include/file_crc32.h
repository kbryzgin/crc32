#ifndef FILE_CRC32_H
#define FILE_CRC32_H

#include <stdint.h>

int file_crc32(const char* path, uint32_t* result);

#endif
