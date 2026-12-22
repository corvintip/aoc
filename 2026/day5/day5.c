#include <stdio.h>
#include "str.h"
#include "fs.h"

int main(int argc, char** argv) {
    int exit_code = 0;

    if (argc < 2) {
        printf("usage: %s <input_file_path>\n", argv[0]);
        return 1;
    }

    string_t* buf = string_new(20);
    if (!buf) {
        printf("err: mem alloc\n");
        return 1;
    }

    fs_error_t err = fs_read_file(argv[1], buf);
    if (err) {
        printf("err: reading data from %s\n", argv[0]);
        exit_code = 1;
        goto clean;
    }

    printf("%s\n", buf->data);

    exit_code = 0;

clean:
    string_free(buf);

    return exit_code;
}
