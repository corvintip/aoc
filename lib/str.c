#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "str.h"
#include "math.h"

string_t* string_new(size_t capacity) {
    string_t* str = (string_t*)malloc(sizeof(string_t));

    if (!str)
        return NULL;

    str->cap = capacity;
    str->len = 0;
    str->data = (char*)malloc(sizeof(char) * capacity);

    if (!str->data) {
        free(str);
        return NULL;
    }

    return str;
}

bool string_valid(string_t* str) {
    return str && str->data && str->cap > 0 && str->cap > str->len;
}

string_err_t string_resize(string_t* dst, size_t required_cap) {
    if (!string_valid(dst))
        return STR_ERR_DST_INVALID;

    if (required_cap <= dst->cap)
        return STR_ERR_OK;

    size_t new_cap = (dst->cap << 1) > required_cap ? (dst->cap << 1) : required_cap;
    dst->data = (char*)realloc(dst->data, new_cap);

    if (!dst->data)
        return STR_ERR_MEM_ALLOC;

    dst->cap = new_cap;

    return STR_ERR_OK;
}

string_err_t string_ncpy(string_t* dst, size_t dst_range_start, string_t* src, size_t src_range_start, size_t len) {
    if (!string_valid(dst))
        return STR_ERR_DST_INVALID;

    if (!string_valid(src))
        return STR_ERR_SRC_INVALID;
    
    if (dst_range_start > dst->len)
        return STR_ERR_DST_INVALID_RANGE;

    if (src_range_start >= src->len)
        return STR_ERR_SRC_INVALID_RANGE;

    size_t range_len = MIN(src_range_start + len, src->len) - src_range_start;
    size_t required_cap = dst_range_start + range_len + 1;

    string_err_t err = string_resize(dst, required_cap);
    if (err)
        return err;

    strncpy(dst->data + dst_range_start, src->data + src_range_start, range_len);
    dst->len = required_cap - 1;
    dst->data[dst->len] = '\0';

    return STR_ERR_OK;
}

string_err_t string_cat_s(string_t* dst, char* src) {
    if (!string_valid(dst))
        return STR_ERR_DST_INVALID;

    if (!src)
        return STR_ERR_SRC_INVALID;

    size_t src_len = strlen(src);
    size_t new_len = dst->len + src_len;
    size_t required_cap = dst->len + src_len + 1;

    string_err_t err = string_resize(dst, required_cap);
    if (err)
        return err;

    strlcat(dst->data, src, sizeof(char) * dst->cap);
    dst->len = new_len;

    return STR_ERR_OK;
}

string_err_t string_cat_c(string_t* dst, char src) {
    if (!string_valid(dst))
        return STR_ERR_DST_INVALID;

    string_err_t err = string_resize(dst, dst->len + 1 + 1);
    if (err)
        return err;

    dst->data[dst->len] = src;
    dst->data[dst->len + 1] = '\0';
    dst->len += 1;

    return STR_ERR_OK;
}

string_err_t string_clean(string_t* dst) {
    if (!string_valid(dst))
        return STR_ERR_DST_INVALID;

    memset(dst->data, 0, dst->cap);
    dst->len = 0;

    return STR_ERR_OK;
}

void string_free(string_t* str) {
    if (!str || !str->data)
        return;
    free(str->data);
    str->data = 0;
    str->len = 0;
    str->cap = 0;
}
