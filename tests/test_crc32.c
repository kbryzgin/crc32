#include <stdio.h>
#include <assert.h>

#include "crc32.h"

void test_crc32_standard(void) {
    const uint8_t bytes[] = "123456789";
    assert(crc32(bytes, sizeof(bytes) - 1) == 0xCBF43926);
}

void test_crc32_empty(void) {
    const uint8_t bytes[] = "";
    assert(crc32(bytes, 0) == 0x00000000);
}

int main(void) {
    test_crc32_standard();
    test_crc32_empty();

    printf("All tests passed!\n");

    return 0;
}
