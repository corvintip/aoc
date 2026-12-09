#include <stdio.h>
#include <assert.h>

#define BUF_LEN 4096
#define MAP_MAX_SZ 200

unsigned int count_rect(char[][MAP_MAX_SZ], size_t, unsigned int, unsigned int);

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("usage: %s <path_to_input_file>\n", argv[0]);
        return 1;
    }

    char* input_file_path = argv[1];
    FILE* f = fopen(argv[1], "r");
    if (!f) {
        printf("error: failed to open %s\n", input_file_path);
        return 1;
    }

    char buf[BUF_LEN];
    size_t read_count = 0;
    char map[MAP_MAX_SZ][MAP_MAX_SZ];

    size_t row_idx = 0;
    size_t col_idx = 0;
    size_t map_sz = 0;

    while((read_count = fread(buf, 1, BUF_LEN, f)) > 0) {
        for (size_t i = 0; i < read_count; ++i) {
            if (buf[i] != '\n') {
                map[row_idx][col_idx++] = buf[i];
                continue;
            }

            if (!map_sz)
                map_sz = col_idx;
            row_idx++;
            col_idx = 0;
        }
    }

    if (ferror(f)) {
        fclose(f);
        printf("error: unknown error while reading data from %s\n", input_file_path);
        return 1;
    }

    unsigned int rect_count = 0;
    for (unsigned int i = 0; i < map_sz; ++i) {
        for (unsigned int j = 0; j < map_sz; ++j) {
            if (map[i][j] != '#')
                continue;
            rect_count += count_rect(map, map_sz, i, j);
        }
    }

    printf("%u\n", rect_count);

    fclose(f);
    return 0;
}

unsigned int count_rect(char map[][MAP_MAX_SZ], size_t map_sz, unsigned int upper_row, unsigned int left_col) {
    assert(upper_row < map_sz);
    assert(left_col < map_sz);

    char upper_left_char = map[upper_row][left_col];
    if (upper_left_char != '#' || !map)
        return 0;

    unsigned right_col_limit = left_col + (map_sz - upper_row);
    right_col_limit = right_col_limit > map_sz ? map_sz : right_col_limit;

    unsigned int rect_count = 0;

    for (unsigned int right_col = left_col + 1; right_col < right_col_limit; ++right_col) {
        unsigned int bottom_row = upper_row + (right_col - left_col);

        char upper_right_char = map[upper_row][right_col];
        if (upper_right_char != '#')
            continue;

        char bottom_left_char = map[bottom_row][left_col];
        if (bottom_left_char != '#')
            continue;

        char bottom_right_char = map[bottom_row][right_col];
        if (bottom_right_char == '#')
            rect_count++;
    }

    return rect_count;
}
