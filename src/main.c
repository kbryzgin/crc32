#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>

#include "file_crc32.h"

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    uint32_t result;

    if (file_crc32(argv[1], &result) == -1) {
        perror("file_crc32");
        return EXIT_FAILURE;
    }

    printf("%08" PRIX32 "\n", result);
    
    return EXIT_SUCCESS;
}
