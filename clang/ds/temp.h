#ifndef VJN_STACK_H
#define VJN_STACK_H

#include <stdalign.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>

typedef struct {
    alignas(max_align_t) size_t cap;
    size_t len;
} _VJN_Stack_Header;

#ifndef VJN_STACK_INITIAL_CAPACITY
#define VJN_STACK_INITIAL_CAPACITY 256
#endif

#define _vjn_stack_hdr(stack_ptr) ((_VJN_Stack_Header *)(stack_ptr) - 1)

#define stack_length(stack_ptr) \
    ((stack_ptr) ? _vjn_stack_hdr(stack_ptr)->len : (size_t)0)

#define stack_capacity(stack_ptr) \
    ((stack_ptr) ? _vjn_stack_hdr(stack_ptr)->cap : (size_t)0)

#define stack_isempty(stack_ptr) \
    ((stack_ptr) == NULL || _vjn_stack_hdr(stack_ptr)->len == 0)

#define stack_push(ptr_to_stack_ptr, value) ({ \
    bool _vjn_ok = false; \
    __auto_type _vjn_pptr = (ptr_to_stack_ptr); \
    if (_vjn_pptr != NULL) { \
        size_t _vjn_elem_size = sizeof(**_vjn_pptr); \
        _VJN_Stack_Header *_vjn_hdr = NULL; \
        if (*_vjn_pptr == NULL) { \
            _vjn_hdr = malloc(sizeof(*_vjn_hdr) + _vjn_elem_size * VJN_STACK_INITIAL_CAPACITY); \
            if (_vjn_hdr != NULL) { \
                _vjn_hdr->len = 0; \
                _vjn_hdr->cap = VJN_STACK_INITIAL_CAPACITY; \
                *_vjn_pptr = (void *)(_vjn_hdr + 1); \
                _vjn_ok = true; \
            } \
        } else { \
            _vjn_hdr = _vjn_stack_hdr(*_vjn_pptr); \
            if (_vjn_hdr->len >= _vjn_hdr->cap) { \
                size_t _vjn_new_cap = _vjn_hdr->cap * 2; \
                _VJN_Stack_Header *_vjn_tmp = realloc( \
                    _vjn_hdr, sizeof(*_vjn_hdr) + _vjn_elem_size * _vjn_new_cap); \
                if (_vjn_tmp != NULL) { \
                    _vjn_hdr = _vjn_tmp; \
                    _vjn_hdr->cap = _vjn_new_cap; \
                    *_vjn_pptr = (void *)(_vjn_hdr + 1); \
                    _vjn_ok = true; \
                } \
            } else { \
                _vjn_ok = true; \
            } \
        } \
        if (_vjn_ok) { \
            (*_vjn_pptr)[_vjn_hdr->len++] = (value); \
        } \
    } \
    _vjn_ok; \
})

#define stack_pop(stack_ptr, value_ptr) ({ \
    bool _vjn_ok = false; \
    __auto_type _vjn_ptr = (stack_ptr); \
    __auto_type _vjn_out = (value_ptr); \
    if (_vjn_ptr != NULL && _vjn_out != NULL) { \
        _VJN_Stack_Header *_vjn_hdr = _vjn_stack_hdr(_vjn_ptr); \
        if (_vjn_hdr->len > 0) { \
            *_vjn_out = _vjn_ptr[--_vjn_hdr->len]; \
            _vjn_ok = true; \
        } \
    } \
    _vjn_ok; \
})

#define stack_top(stack_ptr, value_ptr) ({ \
    bool _vjn_ok = false; \
    __auto_type _vjn_ptr = (stack_ptr); \
    __auto_type _vjn_out = (value_ptr); \
    if (_vjn_ptr != NULL && _vjn_out != NULL) { \
        _VJN_Stack_Header *_vjn_hdr = _vjn_stack_hdr(_vjn_ptr); \
        if (_vjn_hdr->len > 0) { \
            *_vjn_out = _vjn_ptr[_vjn_hdr->len - 1]; \
            _vjn_ok = true; \
        } \
    } \
    _vjn_ok; \
})

#define stack_free(ptr_to_stack_ptr) do { \
    __auto_type _vjn_pptr = (ptr_to_stack_ptr); \
    if (_vjn_pptr != NULL && *_vjn_pptr != NULL) { \
        free(_vjn_stack_hdr(*_vjn_pptr)); \
        *_vjn_pptr = NULL; \
    } \
} while (0)

#endif /* VJN_STACK_H */
