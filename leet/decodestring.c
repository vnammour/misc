/* Fri Dec 11 05:33:53 PM IST 2026 */
/* By: vnammour */
#ifndef STACK_H
#define STACK_H
#include <stdalign.h>
#include <stddef.h> // for size_t
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdio.h>
typedef struct {
    alignas(max_align_t) size_t cap;
    size_t len;
} _VJN_Stack_Header;
/*static inline _VJN_Stack_Header *_vjn_stack_header(const void *stack_ptr) {
    return stack_ptr ? (_VJN_Stack_Header *)stack_ptr - 1 : NULL;
}*/
#ifndef VJN_STACK_INITIAL_CAPACITY
#define VJN_STACK_INITIAL_CAPACITY 256
#endif
#define _vjn_stack_header(stack_ptr)\
    ((stack_ptr) ? ((_VJN_Stack_Header*)(stack_ptr) - 1) : NULL)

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
typedef struct {
    int count;
    int offset;
} Packet;
// holder, current capacity, strlen(holder), needed
char *secure_capacity(char *s, size_t *capacity, size_t len, size_t needed) {
	if (*capacity < len + needed) {
        size_t new_cap = *capacity * 2 > len + needed ? *capacity * 2 : len + needed;
	    char *temp = realloc(s, new_cap);
        if (temp != NULL) {
            s = temp;
            *capacity = new_cap;
        } else {
            // signal out of memory and exit(1)
        }
	}
    return s;
}
char* decodeString(char* s) {
    size_t capacity = 64;
    char *holder = malloc(capacity);
    *holder = '\0';
    char *p = s;
    size_t len = strlen(s);
    size_t hlen = 0;
    Packet *packets = 0;
    while (p < s + len) {
        if (isdigit(*p)) {
            int num = 0;
            while (isdigit(*p) && p < s + len) {
                num = num * 10 + (*p - '0');
                ++p;
            }
            Packet packet;
            packet.count = num;
            packet.offset = 0;
            stack_push(&packets,packet);
        } else if (*p == '[') {
            ++p;
            Packet packet;
            stack_pop(packets,&packet);
            packet.offset = hlen;
            stack_push(&packets,packet);
        } else if (*p == ']') {
            ++p;
            Packet packet;
            stack_pop(packets,&packet);
            size_t unit_len = hlen - packet.offset;
            size_t total_len = packet.count * unit_len;
            size_t copied = unit_len;
            holder = secure_capacity(holder,&capacity,hlen,total_len - unit_len + 1);
            char *src = holder + packet.offset;
            while (copied * 2 <= total_len) {
                memcpy(src + copied, src, copied);
                copied *= 2;
            }
            if (copied < total_len)
                memcpy(src + copied, src, total_len - copied);
            hlen += total_len - unit_len;
            holder[hlen] = '\0';
            /*size_t len = hlen - packet.offset;
            size_t cap = --packet.count * len + 1;
            holder = secure_capacity(holder,&capacity,hlen,cap);
            //void memcpy(dest,src,n)
            char *dest = holder + hlen;
            char *src = holder + packet.offset;
            size_t n = hlen - packet.offset;
            hlen += packet.count * n;
            while (packet.count-- > 0) {
                memcpy(dest,src,n);
                src = dest, dest += n;
            }
            holder[hlen] = '\0';*/
        } else if (islower(*p)) {
            char *t = p;
            while (++p < s + len && islower(*p));
            size_t len = p - t;
            holder = secure_capacity(holder,&capacity,hlen,len + 1);
            memcpy(holder+hlen,t,len);
            hlen += len;
            holder[hlen] = '\0';
        }
    }
    stack_free(&packets);
    return holder;
}
int main(int argc, char *argv[])
{
    char *s = "100[leetcode]";
    char *output = decodeString(s);
    printf("%s\n", output);
    s = "2[2[a]2[b]]";
    output = decodeString(s);
    printf("%s\n", output);
    free(output);
    s = "ab2[cd2[ef]xy]gh";
    output = decodeString(s);
    printf("%s\n", output);
    free(output);
    s = "z";
    output = decodeString(s);
    printf("%s\n", output);
    free(output);
    s = "ab2[c3[d]e]f";
    output = decodeString(s);
    printf("%s\n", output);
    free(output);
    s = "10[a]";
    output = decodeString(s);
    printf("%s\n", output);
    free(output);
    s = "3[a2[c]]";
    output = decodeString(s);
    printf("%s\n", output);
    free(output);
    s = "3[a2[c]]";
    output = decodeString(s);
    printf("%s\n", output);
    free(output);
    s = "xy2[a2[b2[c2[d]]]]ghi";
    output = decodeString(s);
    printf("%s\n", output);
    free(output);
    return 0;
}
