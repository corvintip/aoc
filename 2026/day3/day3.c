#include <stdio.h>
#include <assert.h>
#include <stdbool.h>
#include <string.h>

#define BUF_LEN 4096
#define MAP_MAX_SZ 200

typedef struct {
    int row;
    int col;
} map_coord_t;

unsigned int count_squares(char[][MAP_MAX_SZ], int, map_coord_t, bool);
void print_map(char [][MAP_MAX_SZ], int map_sz);
void print_coord(char [][MAP_MAX_SZ], map_coord_t, char*);

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("usage: %s <path_to_input_file> [include_rotated]\n", argv[0]);
        return 1;
    }

    char* input_file_path = argv[1];
    bool include_rotated = argc > 2 && strcmp(argv[2], "include_rotated") == 0;

    FILE* f = fopen(argv[1], "r");
    if (!f) {
        printf("error: failed to open %s\n", input_file_path);
        return 1;
    }

    char buf[BUF_LEN];
    size_t read_count = 0;
    char map[MAP_MAX_SZ][MAP_MAX_SZ];

    int row_idx = 0;
    int col_idx = 0;
    int map_sz = 0;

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

    //print_map(map, map_sz);

    unsigned int square_count = 0;
    for (int i = 0; i < map_sz; ++i) {
        for (int j = 0; j < map_sz; ++j) {
            if (map[i][j] != '#')
                continue;

            map_coord_t a = { .row = i, .col = j };
            square_count += count_squares(map, map_sz, a, include_rotated);
        }
    }

    printf("%u\n", square_count);

    fclose(f);
    return 0;
}


/**
 * 
 * ...........   ...........   ...........   ...........   ...........
 * ....A.....B   ....A......   ....A......   ....A......   ....A......
 * ...........   .........B.   ...........   ...........   ...........
 * ...........   ...........   ........B..   ...........   D..........
 * ...........   ...........   ...........   .D.....B...   ...........
 * ...........   ...........   ..D........   ...........   ......B.... 
 * ...........   ...D.......   ...........   ...........   ...........
 * ....D.....C   ........C..   ......C....   ....C......   ..C........  <- C seems to sit on the same row for
 * ...........   ...........   ...........   ...........   ...........     each rotation step up to 90 degrees
 * ...........   ...........   ...........   ...........   ...........
 * ...........   ...........   ...........   ...........   ...........
 *
 */
unsigned int count_squares(char map[][MAP_MAX_SZ], int map_sz, map_coord_t a, bool include_rotated) {
    assert(a.row < map_sz);
    assert(a.col < map_sz);

    if (map[a.row][a.col] != '#')
        return 0;


    unsigned square_count = 0;

    // if we rotate a square (ABCD) inside a 2D matrix, @ point 'A',
    // we can observe that for all rotations up to 90 degrees, point 'C'
    // stays on the same row. 
    //
    // Hence, the theoretical biggest rectangle for any given 'A', 
    // is formed by positioning 'C' on last row of the matrix. 
    //
    // Positioning 'C' on the last row of the matrix allows us to compute
    // the side length for the biggest rectangle (max_side_len):
    int max_side_len = map_sz - a.row;

    // rot controls the degree of rotation of the square @ point 'A'. Other ways to put this in
    // the context of a 2D matrix is that each time rot increments by 1, row of 'B'
    // also increments by 1 (and the col decrements by 1). By testing various square
    // size rotations, we can observe that for each time 'B' increments by 1, the column
    // of 'D' decrements by 1. So as long as D.col stays >= 0, rotations are posible.
    // Can't rotate anymore if D.col is 0, because 'D' would be pushed outside the boundaries
    // of the matrix. This observation allows us to compute the maximum number of rotations
    // for a given point 'A'.
    int max_rot = include_rotated ? (a.col < max_side_len ? a.col : max_side_len) : 0;
    for (int rot = 0; rot <= max_rot; ++rot) {
        // distance between A <-> B (**side-length**) = B.col - A.col + rot
        // the **side-length** has to be < max_side_len
        // so: B.col - A.col + rot < max_side_len
        // hence: B.col < max_side_len - rot + A.col
        // or rearranged: B.col < A.col + max_side_len - rot
        // hence, we can say that the highest B.col value for this particular rotation is:
        int max_b_col_for_rot = a.col + max_side_len - rot;

        // cap max_b_col_for_rot to map_sz if it surpases it
        if (max_b_col_for_rot > map_sz)
            max_b_col_for_rot = map_sz;

        for (int b_col = a.col + 1; b_col < max_b_col_for_rot; ++b_col) {
            int side_len = b_col - a.col + rot;

            map_coord_t b = { 
                .row = a.row + rot,
                .col = b_col
            };

            if (map[b.row][b.col] != '#')
                continue;

            map_coord_t d = {
                .row = a.row + side_len - rot,
                .col = a.col - rot ,
            };

            if (map[d.row][d.col] != '#')
                continue;

            map_coord_t c = {
                .row = d.row + rot,
                .col = d.col + side_len - rot,
            };

            if (map[c.row][c.col] == '#')
                square_count++;

            //printf("-------------------------\n");
            //print_coord(map, a, "a");
            //print_coord(map, b, "b");
            //print_coord(map, c, "c");
            //print_coord(map, d, "d");
        }
    }


    return square_count;
}

void print_map(char map[][MAP_MAX_SZ], int map_sz) {
    for (int i = 0; i < map_sz; ++i) {
        for (int j = 0; j < map_sz; ++j)
            printf("%c", map[i][j]);
        printf("\n");
    }
}

void print_coord(char map[][MAP_MAX_SZ], map_coord_t coord, char* name) {
    printf("map[%d][%d] (%s): %c\n", coord.row, coord.col, name, map[coord.row][coord.col]);
}
