#include <stdio.h>
#include "fs.h"
#include "str.h"

#define FS_CHUNK_SZ 4096

fs_error_t fs_read_file(const char* path, string_t* buf) {
    if (!string_valid(buf))
        return FS_ERR_BAD_BUF;

    FILE* f = fopen(path, "r");
    if (!f)
        return FS_ERR_OPEN;

    size_t read_count = 0;
    char internal_buf[FS_CHUNK_SZ];

    while ((read_count = fread(internal_buf, sizeof(char), FS_CHUNK_SZ - 1, f)) > 0) {
        internal_buf[read_count] = '\0';
        string_cat_s(buf, internal_buf);
    }

    if (ferror(f)) {
        fclose(f);
        return FS_ERR_READ;
    }

    fclose(f);
    return FS_OK;
}
