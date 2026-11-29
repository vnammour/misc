/* Fri Nov 27 01:01:54 AM IST 2026 */
/* By: Tia Nammour */
#ifndef HASHMAP_H
#define HASHMAP_H
#include <stdlib.h>
#include <stdbool.h>
#define LINKEDLIST_IMPLEMENTATION
#include "linkedlist.h"
typedef struct {
    size_t len, cap;
    LLNode **ptr;
} HashMap;
static HashMap ht;
inline static size_t len(void) { return ht.len; }
inline static size_t cap(void) { return ht.cap; }
void init(size_t);
void set(int key, LLType data);
bool get(int key, LLType *out_data);
bool rm(int key);
void clear(void (*fn)(LLType));
void foreach(void (*fn)(int key, LLType data, void *ctx), void *ctx);
void hm_print(void (*fn)(const LLType data));
#endif
#ifdef HASHMAP_IMPLEMENTATION
void init(size_t cap) {
    ht.ptr = calloc(cap,sizeof(LLNode*));
    ht.len = 0, ht.cap = cap;
}
// djb2_hash
#include <stdint.h>
inline static int hash(int data) {
    static const uint32_t GOLDEN_RATIO_PRIME = 2654435761U;
    uint32_t hash_value = (uint32_t)data * GOLDEN_RATIO_PRIME;
    return (int)(hash_value % (uint32_t)ht.cap);
}
inline static void rehash() {
    LLNode **temp = calloc(2 * ht.cap,sizeof(LLNode*));
    if (!temp) return;
    for (size_t i = 0; i < ht.cap; i++) {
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
    ht.cap *= 2;
}
void set(int key, LLType data) {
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
    ht.ptr[hashkey] = ll_push_front(ht.ptr[hashkey],key,data);
    ++ht.len;
}
bool get(int key, LLType *out_data) {
    int hashkey = hash(key);
    LLNode *itr = ht.ptr[hashkey];
    while(itr != NULL) {
        if (itr->key == key) {
            if (out_data != NULL) *out_data = itr->data;
            return true;
        }
        itr = itr->next;
    }
    return false;
}
bool rm(int key) {
    int hashkey = hash(key);
    bool isremoved = ll_pluck(&ht.ptr[hashkey],key,0); 
    if (isremoved) --ht.len;
    return isremoved;
}
void clear(void (*fn)(LLType data)) {
    for (LLNode **ptr = ht.ptr; ptr < ht.ptr + ht.cap; ptr++)
        ll_free(ptr,fn);
    ht.len = 0;
}
void foreach(void (*fn)(int key, LLType data, void *ctx), void *ctx) {
    if (!ht.ptr || !fn) return;
    for (size_t i = 0; i < ht.cap; i++)
        for (LLNode *p = ht.ptr[i]; p != 0; p = p->next)
            fn(p->key,p->data,ctx);
}
void hm_print(void (*fn)(LLType data)) {
    printf("cap = %ld, len = %ld\n", ht.cap, ht.len);
    for (LLNode **itr = ht.ptr; itr < ht.ptr + ht.cap; itr++)
        ll_print(*itr,fn);
}
#endif
