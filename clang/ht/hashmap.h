/* Fri Nov 27 01:01:54 AM IST 2026 */
/* By: Tia Nammour */
#ifndef _h_hashmap
#define _h_hashmap
#include <stdlib.h>
#define LINKEDLIST_IMPLEMENTATION
#include "linkedlist.h"
typedef struct {
    size_t len, cap;
    Node **ptr;
} HashMap;
static HashMap ht;
static inline size_t len(void) { return ht.len; }
static inline size_t cap(void) { return ht.cap; }
void init(size_t);
void set(int key, Type data);
bool get(int key, Type *out_data);
bool rm(int key);
void clear(void (*f)(Type));
void foreach(void (*fn)(int key, Type data, void *ctx), void *ctx);
void printhashmap(void (*printdata)(Type data));
#endif
#ifdef HASHMAP_IMPLEMENTATION
void init(size_t cap) {
    ht.ptr = calloc(cap,sizeof(Node*));
    ht.len = 0, ht.cap = cap;
}
// djb2_hash
#include <stdint.h>
static inline int hash(int data) {
    static const uint32_t GOLDEN_RATIO_PRIME = 2654435761U;
    uint32_t hash_value = (uint32_t)data * GOLDEN_RATIO_PRIME;
    return (int)(hash_value % (uint32_t)ht.cap);
}
inline static void rehash() {
    Node **temp = (Node**) calloc(2 * ht.cap,sizeof(Node*));
    if (!temp) return;
    for (size_t i = 0; i < ht.cap; i++) {
        Node *curr = ht.ptr[i];
        while (curr != NULL) {
            int hashkey = hash(curr->key);
            Node *next = curr->next;
            curr->next = temp[hashkey];
            temp[hashkey] = curr;
            curr = next;
        }
    }
    free(ht.ptr);
    ht.ptr = temp;
    ht.cap *= 2;
}
void set(int key, Type data) {
    if ((double)ht.len/ht.cap > 0.75) rehash();
    int hashkey = hash(key);
    // printf("hashkey = %d\n", hashkey);
    Node *itr = ht.ptr[hashkey];
    while (itr != 0) {
        if (itr->key == key) {
            itr->data = data;
            return;
        }
        itr = itr->next;
    }
    ht.ptr[hashkey] = pushfront(ht.ptr[hashkey],key,data);
    ++ht.len;
}
bool get(int key, Type *out_data) {
    int hashkey = hash(key);
    Node *itr = ht.ptr[hashkey];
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
    bool isremoved = pluck(&ht.ptr[hashkey],key,0); 
    if (isremoved) --ht.len;
    return isremoved;
}
void clear(void (*f)(Type data)) {
    for (Node **ptr = ht.ptr; ptr < ht.ptr + ht.cap; ptr++)
        freelist(ptr,f);
    ht.len = 0;
}
void foreach(void (*fn)(int key, Type data, void *ctx), void *ctx) {
    if (!ht.ptr || !fn) return;
    for (size_t i = 0; i < ht.cap; i++)
        for (Node *p = ht.ptr[i]; p != 0; p = p->next)
            fn(p->key,p->data,ctx);
}
void printhashmap(void (*printdata)(Type data)) {
    printf("cap = %ld, len = %ld\n", ht.cap, ht.len);
    for (Node **itr = ht.ptr; itr < ht.ptr + ht.cap; itr++)
        if (*itr) printlist(*itr,printdata);
}
#endif
