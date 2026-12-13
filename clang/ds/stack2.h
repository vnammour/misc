/* Tue Dec  8 04:03:41 AM IST 2026 */
/* By: Tia Nammour */
#ifndef VJN_STACK_H
#define VJN_STACK_H
#include <stdalign.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
typedef struct {
    alignas(max_align_t) size_t len;
    size_t cap;
    size_t perunit;
    void *bufp;
} VJN_Stack_Header;
typedef VJN_Stack_Header Stack;
Stack *init(size_t n, size_t size);
inline static size_t stack_length(Stack *s) {
    return s != NULL ? s->len : 0;
}
inline static size_t stack_capacity(Stack *s) {
    return s != NULL ? s->cap : 0;
}
inline static bool stack_isempty(Stack *s) {
    return s == NULL || s->len == 0;
}
#define push(header,value) ({\
    bool ok = false;\
    if (header && header->len < header->cap) {\
        typedef typeof(value) type;\
        type *bufp = (type*) header->bufp;\
        bufp[header->len++] = value;\
        ok = true;\
    }\
    ok;\
})
#define pop(header,value_ptr) ({\
    bool ok = false;\
    if (header && header->len > 0) {\
        typedef typeof(value_ptr) type;\
        type bufp = (type) header->bufp;\
        *value_ptr = bufp[--header->len];\
        ok = true;\
    }\
    ok;\
})
#define top(header,value_ptr) ({\
    bool ok = false;\
    if (header && header->len > 0) {\
        typedef typeof(value_ptr) type;\
        type bufp = (type) header->bufp;\
        *value_ptr = bufp[header->len-1];\
        ok = true;\
    }\
    ok;\
})
#endif
#ifdef VJN_STACK_IMPLEMENTATION
VJN_Stack_Header *init(size_t n, size_t size) {
    VJN_Stack_Header *header = malloc(sizeof *header + n * size);
    if (!header) return NULL;
    header->len = 0, header->cap = n;
    header->perunit = size;
    header->bufp = header + 1;
    return header;
}
#endif
