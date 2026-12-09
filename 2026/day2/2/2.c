#include <stdio.h>
#include <stdbool.h>
#include <assert.h>
#include <string.h>

#define PROGRAM_BUF_LEN 4096
#define MAX_COLOR 6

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


    size_t read_count = 0;
    char program_buf[PROGRAM_BUF_LEN];
    size_t color_count = 0;
    int colors[MAX_COLOR];
    memset(colors, 0, sizeof(colors));

    while ((read_count = fread(program_buf, 1, PROGRAM_BUF_LEN, f)) > 0) {
        for (size_t i = 0; i < read_count; ++i) {
            if (program_buf[i] == '\n')
                continue;

            int color_code = color_to_code(program_buf[i]);
            assert(color_code < MAX_COLOR);

            colors[color_code]++;
            color_count++;
        }
    }

    if (ferror(f)) {
        printf("error: failed to read data from %s\n", argv[1]);
        fclose(f);
        return 1;
    }


    int crt_color_code = 0;
    size_t distance = 0;

    while (color_count--) {
        int next_color_code_candidate = crt_color_code;
        do {
            if (colors[next_color_code_candidate]) {
                colors[next_color_code_candidate]--;
                distance += (next_color_code_candidate > crt_color_code ? next_color_code_candidate - crt_color_code : MAX_COLOR - crt_color_code + next_color_code_candidate);
                crt_color_code = next_color_code_candidate;
                break;
            }
            next_color_code_candidate = (next_color_code_candidate == 0 ? MAX_COLOR - 1 : next_color_code_candidate - 1);
        } while (next_color_code_candidate != crt_color_code);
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
