/* Tue Dec 29 06:19:40 PM IST 2026 */
/* By: vnammour */
#ifndef DS_H
#define DS_H
#include <stdalign.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
typedef struct {
    alignas(max_align_t) size_t cap;
    size_t len;
    size_t head; // for queue
} Header;
#define INITIAL_CAPACITY 256
// #define set(arr,x) put(arr,x)
// dynamic array
    // __auto_type arr = (arr_arg);
#define length(arr) ((arr) != 0 ? ((Header*)(arr) - 1)->len : 0)
#define capacity(arr) ((arr) != 0 ? ((Header*)(arr) - 1)->cap : 0)
#define freemem(arr)\
do {\
    if ((arr) != NULL) {\
        Header *header = (Header*)(arr) - 1;\
        header->len = header->cap = header->head = 0;\
        free(header);\
    }\
} while(0)
#define pfreemem(ptr_to_arr)\
do {\
    if ((ptr_to_arr) != NULL) {\
        freemem((*ptr_to_arr));\
        (*ptr_to_arr) = NULL;\
    }\
} while(0)
#define foreach(arr, fp)\
do {\
    if (arr == NULL || (fp) == NULL) break;\
    Header *header = (Header*)arr - 1;\
    for (int i = 0; i < header->len; i++)\
        (fp)(arr[i]);\
} while(0)
#define get(arr,index,out_ptr) ({\
    bool ok = false;\
    if (out_ptr != NULL) {\
        Header *header = (Header*)(arr) - 1;\
        if (index < header->len) {\
            *(out_ptr) = arr[index];\
            ok = true;\
        }\
    }\
    ok;\
})
#define set(arr,x)\
do {\
    Header *header = NULL;\
    if (arr == NULL) {\
        header = malloc(sizeof *header + INITIAL_CAPACITY * sizeof *arr);\
        if (!header) break;\
        header->len = 0, header->cap = INITIAL_CAPACITY;\
        header->head = 0;\
        arr = (void*)(header + 1);\
    } else {\
        header = (Header*)arr - 1;\
        if (header->len >= header->cap) {\
            size_t new_capacity = 2 * header->cap;\
            Header *tmp = realloc(header, sizeof *header + new_capacity * sizeof *arr);\
            if (!tmp) break;\
            header = tmp;\
            arr = (void*)(header + 1);\
        }\
    }\
    arr[header->len++] = (x);\
} while(0)
#define put(arr,x) ({\
    bool ok = true;\
    Header *header = NULL;\
    if (arr == NULL) {\
        header = malloc(sizeof *header + INITIAL_CAPACITY * sizeof *arr);\
        if (header) {\
            header->len = 0, header->cap = INITIAL_CAPACITY;\
            header->head = 0;\
            arr = (void*)(header + 1);\
        } else ok = false;\
    } else {\
        header = (Header*)arr - 1;\
        if (header->len >= header->cap) {\
            size_t new_capacity = 2 * header->cap;\
            Header *tmp = realloc(header, sizeof *header + new_capacity * sizeof *arr);\
            if (tmp) {\
                header = tmp;\
                arr = (void*)(header + 1);\
            } else ok = false;\
        }\
    }\
    if (ok) arr[header->len++] = (x);\
    ok;\
})
// stack
#define push(arr,x) put(arr,x)
#define pop(arr,ptr_out) ({\
    bool ok = false;\
    if (arr != NULL) {\
        Header *header = (Header*)arr - 1;\
        if (header->len > 0) {\
            if (ptr_out) *ptr_out = arr[--header->len];\
            ok = true;\
        }\
    }\
    ok;\
})
#define top(arr,ptr_out) ({\
    bool ok = false;\
    if (arr != NULL) {\
        Header *header = (Header*)arr - 1;\
        if (header->len > 0) {\
            if (ptr_out) *ptr_out = arr[header->len-1];\
            ok = true;\
        }\
    }\
    ok;\
})
// queue
#define enqueue(arr,x) put(arr,x)
#define dequeue(arr,ptr_out) ({\
    bool ok = false;\
    if (arr != NULL) {\
        Header *header = (Header*)arr - 1;\
        if (header->head < header->len) {\
            if (ptr_out) *ptr_out = arr[header->head++];\
            if (header->head == header->len)\
                header->head = header->len = 0;\
            ok = true;\
        }\
    }\
    ok;\
})
#endif
