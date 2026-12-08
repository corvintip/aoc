#include <stdio.h>
#include <stdbool.h>
#include <assert.h>

#define PROGRAM_BUF_LEN 4096

//012345
//roygbv
int color_to_code(char);

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("usage: %s <path_to_input_file>\n", argv[0]);
        return 1;
    }


    FILE* f = fopen(argv[1], "r");
    if (!f) { 
        printf("error: failed to open %s\n", argv[1]);
        return 1;
    }

    int crt_color_code = 0;
    size_t distance = 0;
    size_t read_count = 0;
    char program_buf[PROGRAM_BUF_LEN];

    while ((read_count = fread(program_buf, 1, PROGRAM_BUF_LEN, f)) > 0) {
        for (size_t i = 0; i < read_count; ++i) {
            if (program_buf[i] == '\n')
                continue;

            int color_code = color_to_code(program_buf[i]);

            if (color_code > crt_color_code)
                distance += (color_code - crt_color_code);
            else
                distance += (6 - crt_color_code + color_code);

            crt_color_code = color_code;
        }
    }

    if (ferror(f)) {
        printf("error: failed to read data from %s\n", argv[1]);
        fclose(f);
        return 1;
    }

    printf("%lu\n", distance);

    fclose(f);
    return 0;
}

int color_to_code(char color) {
    switch (color) {
        case 'r':
            return 0;
        case 'o':
            return 1;
        case 'y':
            return 2;
        case 'g':
            return 3;
        case 'b':
            return 4;
        case 'v':
            return 5;
        default:
            // imposible: unknown color code
            assert(0 == 1);
    }
}
