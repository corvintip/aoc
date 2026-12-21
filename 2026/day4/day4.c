#include <stdio.h>
#include <assert.h>
#include <stdbool.h>
#include <string.h>
#include <stdbool.h>
#include "str.h"

#define BUF_LEN 4096
#define MAX_BARCODE_LEN 20

unsigned compute_barcode_cost(string_t*);

int main(int argc, char** argv) {

    if (argc < 2) {
        printf("usage: %s <path_to_input_file> [part2]\n", argv[0]);
        return 1;
    }

    int exit_code = 1;
    char* input_file_path = argv[1];
    bool part2 = false;

    if (argc > 2 && strcmp(argv[2], "part2") == 0) {
        part2 = true;
    }

    FILE* f = fopen(argv[1], "r");
    if (!f) {
        printf("error: failed to open %s\n", input_file_path);
        return 1;
    }


    char buf[BUF_LEN];
    string_t* barcode = string_new(MAX_BARCODE_LEN);
    size_t read_count = 0;
    unsigned total_cost = 0;

    while((read_count = fread(buf, 1, BUF_LEN, f)) > 0) {
        for (size_t i = 0; i < read_count; ++i) {
            if (buf[i] != '\n') {
                string_cat_c(barcode, buf[i]);
                continue;
            }

            if (part2)
                continue;

            total_cost += compute_barcode_cost(barcode);
            string_clean(barcode);
        }
    }

    if (ferror(f)) {
        printf("error: unknown error while reading data from %s\n", input_file_path);
        goto cleanup;
    }

    if (part2)
        total_cost = compute_barcode_cost(barcode);

    printf("%d\n", total_cost);

    exit_code = 0;

cleanup:
    if (f)
        fclose(f);
    if (barcode)
        string_free(barcode);

    return exit_code;
}

unsigned compute_barcode_cost(string_t* barcode) {
    size_t cost = 0;

    if (!barcode) 
        return cost;

    string_t* candidate = string_new(20);

    if (!candidate) {
        return cost;
    }

    size_t candidate_len = 1;
    size_t candidate_idx = 0;
    size_t barcode_idx = 0;

    string_err_t err = string_ncpy(candidate, 0, barcode, 0, candidate_len);

    if (err)
        goto cleanup;

    while (barcode_idx < barcode->len) {
        if (barcode->data[barcode_idx] == candidate->data[candidate_idx] || 
            barcode->data[barcode_idx] == '?' ||
            candidate->data[candidate_idx] == '?') {
            if (candidate->data[candidate_idx] == '?') {
                candidate->data[candidate_idx] = barcode->data[barcode_idx];
            }

            candidate_idx = (candidate_idx + 1) % candidate_len;
            barcode_idx++;
            continue;
        } 

        candidate_idx = 0;
        candidate_len++;
        barcode_idx = candidate_len;

        err = string_ncpy(candidate, 0, barcode, 0, candidate_len);

        if (err)
            goto cleanup;
    }

    cost = candidate->len;

cleanup:
    if (candidate)
        string_free(candidate);

    return cost;

}

