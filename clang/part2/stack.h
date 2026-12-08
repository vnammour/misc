/* Tue Dec  8 04:03:41 AM IST 2026 */
/* By: Tia Nammour */
#ifndef VJN_STACK_H
#define VJN_STACK_H
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
typedef struct {
    size_t len;
    size_t cap;
    void *bufp;
} Header;
Header *init(size_t n);
typedef Header Stack;
#endif
#ifdef VJN_STACK_IMPLEMENTATION
Header *init(size_t n) {
    Header *header = malloc(sizeof *header + n);
    if (!header) return NULL;
    header->len = 0, header->cap = n;
    header->bufp = header + 1;
    return header;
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
#endif
