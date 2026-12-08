#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <assert.h>

#define BUF_SZ 12
#define MAX_ID 1000
#define RANKING_MAX_LEN 3
#define RANKING_ENTRY_ID 0
#define RANKING_ENTRY_ID_FREQ 1
#define RANKING_ENTRY_LEN RANKING_ENTRY_ID_FREQ + 1
#define RANKING_INIT_VAL -1

void print_usage(const char*);
void reevaluate_ranking(int[][RANKING_ENTRY_LEN], int, int);
void print_ranking(int[][RANKING_ENTRY_LEN]);
void init_ranking(int[][RANKING_ENTRY_LEN]);

int main(int argc, char** argv) {
    if (argc < 2) {
        print_usage(argv[0]);
        return 1;
    }

    const char* f_name = argv[1];

    FILE* f = fopen(f_name, "r");
    if (!f) {
        printf("error: failed to open %s for reading\n", f_name);
        return 1;
    }

    int ranking[RANKING_MAX_LEN][RANKING_ENTRY_LEN];
    init_ranking(ranking);

    unsigned id_freq[MAX_ID] = { 0 };

    char buf[BUF_SZ] = { '\0' };
    size_t buf_idx = 0;
    size_t n_read = 0;

    while ((n_read = fread(buf + buf_idx, 1, 1, f)) == 1) { 
        if (buf[buf_idx++] != '\n')
            continue;

        buf[buf_idx - 1] = '\0'; 
        buf_idx = 0;

        int id = atoi(buf);
        assert(id < 1000);
        id_freq[id]++;
    }

    if (ferror(f)) {
        printf("error: unknown error occurred while reading from %s\n", f_name);
        fclose(f);
        return 1;
    }

    for (int i = 0; i < MAX_ID; ++i) {
        if (id_freq[i] == 0)
            continue;

        reevaluate_ranking(ranking, i, id_freq[i]);
    }

    print_ranking(ranking);
    fclose(f);
    
    return 0;
}

void init_ranking(int ranking[][RANKING_ENTRY_LEN]) {
    for (int i = 0; i < RANKING_MAX_LEN; ++i) {
        ranking[i][RANKING_ENTRY_ID] = RANKING_INIT_VAL;
        ranking[i][RANKING_ENTRY_ID_FREQ] = RANKING_INIT_VAL;
    }
}

void print_ranking(int ranking[][RANKING_ENTRY_LEN]) {
    int prod = 1;
    for (int i = 0; i < RANKING_MAX_LEN; ++i) {
        printf("%d: %d\n", ranking[i][RANKING_ENTRY_ID], ranking[i][RANKING_ENTRY_ID_FREQ]);
        prod *= ranking[i][RANKING_ENTRY_ID];
    }
    printf("%d\n", prod);
}

void reevaluate_ranking(int ranking[][RANKING_ENTRY_LEN], int id, int id_freq) {
    for (int i = 0; i < RANKING_MAX_LEN; ++i) {
        if (ranking[i][RANKING_ENTRY_ID] == RANKING_INIT_VAL) {
            ranking[i][RANKING_ENTRY_ID] = id;
            ranking[i][RANKING_ENTRY_ID_FREQ] = id_freq;
            return;
        }

        if (id == ranking[i][RANKING_ENTRY_ID]) {
            ranking[i][RANKING_ENTRY_ID_FREQ] = id_freq;
            return;
        }

        if (id_freq > ranking[i][RANKING_ENTRY_ID_FREQ])
            continue;

        for (int j = RANKING_MAX_LEN - 1; j > i; --j) {
            ranking[j][RANKING_ENTRY_ID] = ranking[j - 1][RANKING_ENTRY_ID];
            ranking[j][RANKING_ENTRY_ID_FREQ] = ranking[j - 1][RANKING_ENTRY_ID_FREQ];
        }

        ranking[i][RANKING_ENTRY_ID] = id;
        ranking[i][RANKING_ENTRY_ID_FREQ] = id_freq;

        return;
    }
}

void print_usage(const char* program_name) {
    printf("usage: %s <path_to_input_file>\n", program_name);
}


