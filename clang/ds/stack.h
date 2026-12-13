/* Sun Dec 13 11:38:46 AM IST 2026 */
/* By: Tia Nammour */
#ifndef STACK_H
#define STACK_H
#include <stdalign.h>
#include <stddef.h> // for size_t
#include <stdbool.h>
#include <stdlib.h>
typedef struct {
    alignas(max_align_t) size_t cap;
    size_t len;
} _VJN_Stack_Header;
#ifndef VJN_Stack_Initial_Capacity
#define VJN_Stack_Initial_Capacity 256
#endif
// static const size_t _vjn_initial_capacity = 256;
#define _vjn_stack_header(stack_ptr) ((_VJN_Stack_Header*)(stack_ptr) - 1)

#define stack_length(stack_ptr)\
    ((stack_ptr) != 0) ? _vjn_stack_header(stack_ptr)->len : (size_t)0;

#define stack_capacity(stack_ptr)\
    ((stack_ptr) != 0) ? _vjn_stack_header(stack_ptr)->cap : (size_t)0;

#define stack_push(ptr_to_stack_ptr, value) ({\
    bool _vjn_ok = false;\
    __auto_type _vjn_pptr = (ptr_to_stack_ptr);\
    if (_vjn_pptr != NULL) {\
        _VJN_Stack_Header *_vjn_header = 0;\
        if (*_vjn_pptr == NULL) {\
            _vjn_header = malloc(sizeof(*_vjn_header) + sizeof(**_vjn_header) * VJN_STACK_INITIAL_CAPACITY;\
            if (_vjn_header != NULL) {\
                _vjn_len = 0;\
                _vjn_cap = VJN_STACK_INITIAL_CAPACITY;\
                *_vjn_pptr = (void*)(_vjn_header + 1);\
                _vjn_ok = true;\
            }\
        } else {\
            _vjn_header = (_VJN_Stack_Header*)(*_vjn_pptr) - 1;\
            if (_vjn_header->len >= _vjn_header_cap) {\
                size_t _vjn_new_cap = _vjn_header->cap * 2;\
                _VJN_Stack_Header *_vjn_tmp = realloc(_vjn_header,\
                    sizeof(*_vjn_header) + sizeof(**_vjn_pptr) * _vjn_new_cap);\
                if (_vjn_tmp) {\
                    _vjn_header = _vjn_tmp;\
                    _vjn_header->cap = _vjn_new_cap;\
                    *_vjn_pptr = (void*)(_vjn_header + 1);\
                    _vjn_ok = true;\
                }\
            } else {\
                _vjn_ok = true;\
            }\
        }\
    }\
    if (_vjn_ok) {\
        (*_vjn_pptr)[_vjn_header->len++] = (value);\
    }\
    _vjn_ok;\
})

#define stack_pop(stack_ptr,value_ptr) ({\
    bool _vjn_ok = false;\
    if((stack_ptr)) {\
        _VJN_Stack_Header *_vjn_header = (_VJN_Stack_Header*)(stack_ptr) - 1;\
        if (_vjn_header->len > 0) {\
            *(value_ptr) = (stack_ptr)[--_vjn_header->len];\
            _vjn_ok = true;\
        }\
    }\
    _vjn_ok;\
})
#define stack_top(stack_ptr,value_ptr) ({\
    bool _vjn_ok = false;\
    if ((stack_ptr)) {\
        _VJN_Stack_Header *_vjn_header = (_VJN_Stack_Header*) (stack_ptr) - 1;\
        if (_vjn_header->len > 0) {\
            *(value_ptr) = (stack_ptr)[_vjn_header->len-1];\
            _vjn_ok = true;\
        }\
    }\
    _vjn_ok;\
})
#define stack_isempty(stack_ptr) ({\
    bool _vjn_ok = true;\
    if ((stack_ptr) != 0) {\
        _VJN_Stack_Header *_vjn_header = (_VJN_Stack_Header*)(stack_ptr) - 1;\
        _vjn_ok = _vjn_header->len == 0;\
    }\
    _vjn_ok;\
})
#define stack_free(stack_ptr) {\
    if ((stack_ptr) != 0) {\
        _VJN_Stack_Header *_vjn_header = (_VJN_Stack_Header*)(stack_ptr) - 1;\
        free(_vjn_header);\
    }\
}
#endif
