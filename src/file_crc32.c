#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <errno.h>

#include "crc32.h"
#include "file_crc32.h"

int file_crc32(const char* path, uint32_t* result) {
    if (path == NULL || result == NULL) {
        errno = EINVAL;
        return -1;
    }

    int fd = open(path, O_RDONLY);
    if (fd == -1) return -1;

    struct stat st;

    if (fstat(fd, &st) == -1) {
        int saved_errno = errno;
        close(fd);
        errno = saved_errno;
        return -1;
    }

    if (!S_ISREG(st.st_mode)) {
        close(fd);
        errno = EINVAL;
        return -1;
    }

    if (st.st_size == 0) {
        *result = 0;
        return close(fd);
    }
    
    if (st.st_size < 0 || (uintmax_t)st.st_size > SIZE_MAX) {
        close(fd);
        errno = EOVERFLOW;
        return -1;
    }
    
    void* data = mmap(NULL, (size_t)st.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
    if (data == MAP_FAILED) {
        int saved_errno = errno;
        close(fd);
        errno = saved_errno;
        return -1;
    }

    *result = crc32(data, (size_t)st.st_size);

    if (munmap(data, (size_t)st.st_size) == -1) {
        int saved_errno = errno;
        close(fd);
        errno = saved_errno;
        return -1; 
    }
    
    return close(fd);
}
