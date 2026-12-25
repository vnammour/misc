/* Thu Dec 24 11:51:50 AM IST 2026 */
/* By: vnammour */
#ifndef QUEUE_H
#define QUEUE_H
#include <stdbool.h>
#include <stdalign.h>
#include <stddef.h>
#include <stdlib.h>
typedef struct {
    alignas(max_align_t) size_t cap;
    size_t head_index;
    size_t tail_index;
} _VJN_Queue_Header;
static inline _VJN_Queue_Header *_vjn_queue_header(const void *queue_ptr) {
    return queue_ptr ? (_VJN_Queue_Header*)queue_ptr - 1 : NULL;
}
#ifndef VJN_QUEUE_INITIAL_CAPACITY
#define VJN_QUEUE_INITIAL_CAPACITY 256
#endif

#define queue_capacity(queue_ptr)\
    ((queue_ptr) ? _vjn_queue_header(queue_ptr)->cap : (size_t)0)
#define queue_isempty(queue_ptr)\
    ((queue_ptr) == NULL || _vjn_queue_header(queue_ptr)->head_index ==\
     _vjn_queue_header(queue_ptr)->tail_index)
#define queue_enqueue(ptr_to_queue_ptr, value) ({\
    bool _vjn_ok = false;\
    __auto_type _vjn_pptr = (ptr_to_queue_ptr);\
    _VJN_Queue_Header *_vjn_header = NULL;\
    if (_vjn_pptr != NULL) {\
        _vjn_header = _vjn_queue_header(*_vjn_pptr);\
        if (_vjn_header == NULL) {\
            _vjn_header = malloc(sizeof(*_vjn_header) + sizeof(**_vjn_pptr) * VJN_QUEUE_INITIAL_CAPACITY);\
            if (_vjn_header != NULL) {\
                _vjn_header->cap = VJN_QUEUE_INITIAL_CAPACITY;\
                _vjn_header->head_index = 0;\
                _vjn_header->tail_index = 0;\
                *_vjn_pptr = (void*)(_vjn_header + 1);\
                _vjn_ok = true;\
            }\
        } else {\
            size_t _vjn_diff = (_vjn_header->tail_index + 1) % _vjn_header->cap;\
            if (_vjn_diff == _vjn_header->head_index) {\
                size_t _vjn_new_cap = _vjn_header->cap * 2;\
                _VJN_Queue_Header *_vjn_tmp = realloc(_vjn_header,\
                    sizeof(*_vjn_header) + sizeof(**_vjn_pptr) * _vjn_new_cap);\
                if (_vjn_tmp != NULL) {\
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
        (*_vjn_pptr)[_vjn_header->tail_index++] = (value);\
    }\
    _vjn_ok;\
})
#define queue_dequeue(queue_ptr,value_ptr) ({\
    bool _vjn_ok = false;\
    __auto_type _vjn_ptr = (queue_ptr);\
    __auto_type _vjn_out = (value_ptr);\
    if (_vjn_ptr != NULL) {\
        _VJN_Queue_Header *_vjn_header = _vjn_queue_header(_vjn_ptr);\
        if(_vjn_header->head_index != _vjn_header->tail_index) {\
            if(_vjn_out) *_vjn_out = _vjn_ptr[_vjn_header->head_index];\
            _vjn_header->head_index = _vjn_header->head_index + 1 == _vjn_header->cap ? (size_t)0 : _vjn_header->head_index + 1;\
            _vjn_ok = true;\
        }\
    }\
    _vjn_ok;\
})
#define queue_free(ptr_to_queue_ptr) do {\
    __auto_type _vjn_pptr = (ptr_to_queue_ptr);\
    if (_vjn_pptr && *_vjn_pptr) {\
        free(_vjn_queue_header(*_vjn_pptr));\
        *_vjn_pptr = NULL;\
    }\
}while(0)
#endif
