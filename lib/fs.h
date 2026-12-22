#ifndef FS_H_
#define FS_H_

#include "str.h"

typedef enum {
    FS_OK,
    FS_ERR_OPEN,
    FS_ERR_READ,
    FS_ERR_BAD_BUF
} fs_error_t;

fs_error_t fs_read_file(const char*, string_t*);

#endif
