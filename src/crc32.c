#include "crc32.h"

#define CRC32_POLYNOMIAL 0xEDB88320u

uint32_t crc32(const uint8_t* bytes, size_t length) {
    uint32_t crc = 0xFFFFFFFFu;

    for (size_t i = 0; i < length; i++) {
        crc ^= bytes[i];
        
        for (int k = 8; k > 0; k--) {
            if ((crc & 1u) == 1) {
                crc = (crc >> 1) ^ CRC32_POLYNOMIAL;
            } else {
                crc >>= 1;
            }
        }
    }

    return ~crc;
}
