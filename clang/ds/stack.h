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
static inline _VJN_Stack_Header *_vjn_stack_header(const void *stack_ptr) {
    return stack_ptr ? (_VJN_Stack_Header *)stack_ptr - 1 : NULL;
}
#ifndef VJN_STACK_INITIAL_CAPACITY
#define VJN_STACK_INITIAL_CAPACITY 256
#endif
// static const size_t _vjn_initial_capacity = 256;
// #define _vjn_stack_header(stack_ptr)\
//     ((stack_ptr) ? ((_VJN_Stack_Header*)(stack_ptr) - 1) : NULL)

#define stack_length(stack_ptr)\
    ((stack_ptr) ? _vjn_stack_header(stack_ptr)->len : (size_t)0)

#define stack_capacity(stack_ptr)\
    ((stack_ptr) ? _vjn_stack_header(stack_ptr)->cap : (size_t)0)

#define stack_isempty(stack_ptr)\
    ((stack_ptr) == NULL || _vjn_stack_header(stack_ptr)->len == 0)

#define stack_push(ptr_to_stack_ptr, value) ({\
    bool _vjn_ok = false;\
    __auto_type _vjn_pptr = (ptr_to_stack_ptr);\
    _VJN_Stack_Header *_vjn_header = 0;\
    if (_vjn_pptr != NULL) {\
        if (*_vjn_pptr == NULL) {\
            _vjn_header = malloc(sizeof(*_vjn_header) + sizeof(**_vjn_pptr) * VJN_STACK_INITIAL_CAPACITY);\
            if (_vjn_header != NULL) {\
                _vjn_header->len = 0;\
                _vjn_header->cap = VJN_STACK_INITIAL_CAPACITY;\
                *_vjn_pptr = (void*)(_vjn_header + 1);\
                _vjn_ok = true;\
            }\
        } else {\
            _vjn_header = (_VJN_Stack_Header*)(*_vjn_pptr) - 1;\
            if (_vjn_header->len >= _vjn_header->cap) {\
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
    __auto_type _vjn_ptr = (stack_ptr);\
    __auto_type _vjn_out = (value_ptr);\
    if(_vjn_ptr != NULL) {\
        _VJN_Stack_Header *_vjn_header = (_VJN_Stack_Header*)(_vjn_ptr) - 1;\
        if (_vjn_header->len > 0) {\
            if (_vjn_out) *_vjn_out = _vjn_ptr[--_vjn_header->len];\
            else --_vjn_header->len;\
            _vjn_ok = true;\
        }\
    }\
    _vjn_ok;\
})
#define stack_top(stack_ptr,value_ptr) ({\
    bool _vjn_ok = false;\
    __auto_type _vjn_ptr = (stack_ptr);\
    __auto_type _vjn_out = (value_ptr);\
    if (_vjn_ptr != NULL && _vjn_out != NULL) {\
        _VJN_Stack_Header *_vjn_header = (_VJN_Stack_Header*)_vjn_ptr - 1;\
        if (_vjn_header->len > 0) {\
            *_vjn_out = _vjn_ptr[_vjn_header->len-1];\
            _vjn_ok = true;\
        }\
    }\
    _vjn_ok;\
})
#define stack_free(ptr_to_stack_ptr) do {\
    __auto_type _vjn_pptr = (ptr_to_stack_ptr);\
    if (_vjn_pptr && *_vjn_pptr) {\
        free(_vjn_stack_header(*_vjn_pptr));\
        *_vjn_pptr = NULL;\
    }\
} while(0)
#endif
