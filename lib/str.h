#ifndef STR_H_
#define STR_H_

#include <stdbool.h>
#include <stdlib.h>

typedef struct {
    char* data;
    size_t len;
    size_t cap;
} string_t;

typedef enum {
    STR_ERR_OK = 0,
    STR_ERR_DST_INVALID,
    STR_ERR_DST_INVALID_RANGE,
    STR_ERR_SRC_INVALID,
    STR_ERR_SRC_INVALID_RANGE,
    STR_ERR_MEM_ALLOC
} string_err_t;

bool string_valid(string_t*);
string_t* string_new(size_t);
string_err_t string_ncpy(string_t*, size_t, string_t*, size_t, size_t);
string_err_t string_cat_s(string_t*, char*);
string_err_t string_cat_c(string_t*, char);
string_err_t string_resize(string_t*, size_t);
string_err_t string_clean(string_t*);
void string_free(string_t*);

#endif
