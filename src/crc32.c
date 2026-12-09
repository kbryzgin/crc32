#include "crc32.h"

#define CRC32_POLYNOMIAL 0xEDB88320u

uint32_t crc32(const uint8_t* bytes, size_t length) {
    uint32_t crc = 0xFFFFFFFFu;

    for (size_t i = 0; i < length; i++) {
        crc ^= bytes[i];
    }

    return ~crc;
}
