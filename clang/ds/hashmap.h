/* Fri Nov 27 01:01:54 AM IST 2026 */
/* By: Tia Nammour */
#ifndef HASHMAP_H
#define HASHMAP_H
#include <stdbool.h>
#include <stddef.h>
#include "linkedlist.h"
typedef struct {
    size_t len, cap;
    LLNode **ptr;
} HashMap;
void hm_init(size_t);
size_t hm_len(void);
size_t hm_cap(void);
void hm_set(int key, LLType data);
bool hm_get(int key, LLType *out_data);
bool hm_rm(int key);
void hm_clear(void (*fn)(LLType));
void hm_destroy(void (*fn)(LLType data));
void hm_foreach(void (*fn)(int key, LLType data, void *ctx), void *ctx);
void hm_print(void (*fn)(const LLType data));
#endif
#ifdef HASHMAP_IMPLEMENTATION
#define LINKEDLIST_IMPLEMENTATION
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "linkedlist.h"
static HashMap ht;
size_t hm_len(void) { return ht.len; }
size_t hm_cap(void) { return ht.cap; }
void hm_init(size_t cap) {
    if (cap == 0) cap = 16;
    ht.ptr = calloc(cap, sizeof *ht.ptr);
    if (!ht.ptr) {
        ht.cap = 0, ht.len = 0;
        return;
    }
    ht.len = 0;
    ht.cap = cap;
}
// Knuth's 32-bit multiplicative hash.
inline static int hash(int data) {
    static const uint32_t GOLDEN_RATIO_PRIME = 2654435761U;
    uint32_t hash_value = (uint32_t)data * GOLDEN_RATIO_PRIME;
    return (int)(hash_value % (uint32_t)ht.cap);
}
inline static void rehash() {
    size_t old_cap = ht.cap;
    size_t new_cap = 2 * old_cap;
    LLNode **temp = calloc(new_cap,sizeof *temp);
    if (!temp) return;
    ht.cap = new_cap;
    for (size_t i = 0; i < old_cap; i++) {
        LLNode *curr = ht.ptr[i];
        while (curr != NULL) {
            int hashkey = hash(curr->key);
            LLNode *next = curr->next;
            curr->next = temp[hashkey];
            temp[hashkey] = curr;
            curr = next;
        }
    }
    free(ht.ptr);
    ht.ptr = temp;
}
void hm_set(int key, LLType data) {
    if (!ht.ptr) return;
    if ((double)ht.len/ht.cap > 0.75) rehash();
    int hashkey = hash(key);
    // printf("hashkey = %d\n", hashkey);
    LLNode *itr = ht.ptr[hashkey];
    while (itr != 0) {
        if (itr->key == key) {
            itr->data = data;
            return;
        }
        itr = itr->next;
    }
    LLNode *n = ll_push_front(ht.ptr[hashkey],key,data);
    if (n != ht.ptr[hashkey]) {
        ht.ptr[hashkey] = n;
        ++ht.len;
    }
}
bool hm_get(int key, LLType *out_data) {
    if (!ht.ptr) return false;
    LLNode *itr = ht.ptr[hash(key)];
    while(itr != NULL) {
        if (itr->key == key) {
            if (out_data != NULL) *out_data = itr->data;
            return true;
        }
        itr = itr->next;
    }
    return false;
}
bool hm_rm(int key) {
    if (!ht.ptr) return false;
    bool isremoved = ll_pluck(&ht.ptr[hash(key)],key,0); 
    if (isremoved) --ht.len;
    return isremoved;
}
void hm_clear(void (*fn)(LLType data)) {
    if (!ht.ptr) return;
    for (LLNode **ptr = ht.ptr; ptr < ht.ptr + ht.cap; ptr++)
        ll_free(ptr,fn);
    ht.len = 0;
}
void hm_destroy(void (*fn)(LLType data)) {
    hm_clear(fn);
    free(ht.ptr);
    ht.ptr = 0;
    ht.cap = 0;
}
void hm_foreach(void (*fn)(int key, LLType data, void *ctx), void *ctx) {
    if (!ht.ptr || !fn) return;
    for (size_t i = 0; i < ht.cap; i++)
        for (LLNode *p = ht.ptr[i]; p != 0; p = p->next)
            fn(p->key,p->data,ctx);
}
void hm_print(void (*fn)(LLType data)) {
    printf("cap = %zu, len = %zu\n", ht.cap, ht.len);
    if (!ht.ptr) return;
    for (LLNode **itr = ht.ptr; itr < ht.ptr + ht.cap; itr++)
        ll_print(*itr,fn);
}
#endif
