#ifndef STR_H_
#define STR_H_

typedef struct {
    char* data;
    size_t len;
    size_t cap;
} string_t;

typedef enum {
    ERR_OK = 0,
    ERR_DST_INVALID,
    ERR_DST_INVALID_RANGE,
    ERR_SRC_INVALID,
    ERR_SRC_INVALID_RANGE,
    ERR_MEM_ALLOC
} string_err_t;

bool string_valid(string_t*);
string_t* string_new(size_t);
string_err_t string_ncpy(string_t*, size_t, string_t*, size_t, size_t);
string_t* string_cat_s(string_t*, char*);
string_t* string_cat_c(string_t*, char);
string_err_t string_resize(string_t*, size_t);
string_t* string_clean(string_t*);
void string_free(string_t*);

#endif
