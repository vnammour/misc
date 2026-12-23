/* Fri Nov 27 01:35:28 AM IST 2026 */
/* By: Tia Nammour */
#include <stdio.h>
#define HASHMAP_IMPLEMENTATION
#define LL_DATA_TYPE
typedef struct LLNode* Type;
#include "../hashmap.h"
void printnode(LLNode *node) {
    while (node != 0) {
        printf("[%d]->", node->key);
        node = node->next;
    }
    printf("~/");
}
void freenode(LLNode *node) {
    while (node != 0) {
        LLNode *curr = node;
        node = node->next;
        free(curr);
    }
}
int main(int argc, char *argv[])
{
    int arr[] = {10,11,12,13,14,10};
    int len = sizeof(arr)/sizeof(*arr);
    hm_init(10);
    for (int i = 0; i < len; i++) {
        LLNode *node = 0;
        if (hm_get(arr[i],&node))
            node = ll_pushback(node,i,0);
        else {
            node = ll_pushfront(node,i,0);
            hm_set(arr[i],node);
        }
    }
    hm_print(printnode);
    hm_clear(freenode);
    hm_print(printnode);
    /*for (int i = 0; i < len; i++) {
        LLNode *node = 0;
        if(get(arr[i],&node)) {
            printf("key %d: ", arr[i]);
            printlist(node, 0);
            freelist(&node,0);
            printlist(node,0);
            rm(arr[i]);
        }
    }
    printhashmap(printnode);
    for (int i = 0; i < len; i++) {
        LLNode *node = 0;
        if (get(arr[i],&node))
            printlist(node,0);
    }*/
}
