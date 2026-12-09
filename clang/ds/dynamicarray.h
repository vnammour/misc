/* Fri Dec  4 03:11:39 PM IST 2026 */
/* By: vnammour */
#ifndef DYNAMICARRAY_H
#define DYNAMICARRAY_H
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
typedef struct {
    size_t len, cap;
} VJN_DA_Header;
#define VJN_DA_INITIAL_CAPACITY 256
// #define length(arr) do { size_t len = ((VJN_DA_Header*)arr-1)->len; return len; } while(0)
#define da_length(arr) (arr != 0 ? ((VJN_DA_Header*)arr-1)->len : 0)
#define da_capacity(arr) (arr != 0 ? ((VJN_DA_Header*)arr-1)->cap : 0)
#define put(arr,x)\
do {\
    VJN_DA_Header *header = 0;\
    if (arr == 0) {\
        header = malloc(sizeof(*arr) * VJN_DA_INITIAL_CAPACITY + sizeof *header);\
        if (header) {\
            header->len = 0, header->cap = VJN_DA_INITIAL_CAPACITY;\
            arr = (void*)(header + 1); \
        } else {\
            fprintf(stderr,"error %d %s\n", errno, errno == ENOMEM ? "Out of memory" : "other");\
        }\
    } else {\
        header = (VJN_DA_Header*)arr - 1;\
        if (header->len >= header->cap) {\
            size_t new_cap = 2 * header->cap;\
            header = realloc(header,sizeof(*arr) * new_cap + sizeof *header);\
            if (header) {\
                header->cap = new_cap;\
                arr = (void*)(header+1);\
            } else {\
                fprintf(stderr,"error %d %s\n", errno, errno == ENOMEM ? "Out of memory" : "other");\
            }\
        }\
    }\
    if (header) arr[header->len++] = x;\
} while(0)
#endif
