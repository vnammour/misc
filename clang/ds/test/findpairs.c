/* Tue Dec  1 02:12:32 PM IST 2026 */
/* By: Tia Nammour */
#include <stdio.h>
#include <stdlib.h>
#define HASHMAP_IMPLEMENTATION
typedef struct Link {
    int data;
    struct Link *next;
} Link;
#define LL_DATA_TYPE Link*
#include "../hashmap.h"
#define min(a,b) (a) < (b) ? (a) : (b)
#define max(a,b) (a) > (b) ? (a) : (b)
void printlink(int key, Link *data, void *ctx) {
    printf("[%d%s", key, data != 0 ? ": (" : "");
    while (data) {
        printf("%d%s", data->data, data->next != 0 ? "->" : ")");
        data = data->next;
    }
    printf("]\n");
}
int main(int argc, char *argv[]) {
    int arr[] = {1,1,1,8,10,13,-1,0,4,5,10,13,1};
    int len = (int) sizeof(arr)/sizeof(*arr);
    int sum = 1;
    hm_init(16);
    for (int i = 0; i < len; i++) {
        Link *n = malloc(sizeof *n);
        n->data = i, n->next = 0;
        Link *node = 0;
        // with push front
        hm_get(arr[i], &node);
        n->next = node;
        hm_set(arr[i], n);

        // find sum pairs...
        node = 0;
        int comp = sum - arr[i];
        if(hm_get(comp,&node)) {
            printlink(i,node,0);
        }

        // with push back.
        /*if (hm_get(arr[i],&node)) {
            // push back
            Link **curr = &node;
            while (*curr) curr = &(*curr)->next;
            *curr = n;
        }
        else {
            printf("setting...\n");
            hm_set(arr[i],n);
        }*/
    }
    printf("\nforeach part...\n");
    hm_foreach(printlink,0);
    hm_destroy((void*)free);
}
int main2(int argc, char *argv[]) {
    int arr[] = {4,4,4,8,10,13,-1,0,4,5,10,13};
    int len = (int) sizeof(arr)/sizeof(*arr);
    int sum = 9;
    hm_init(16);
    Link *node;
    for (int i = 0; i < len; i++) {
        int comp = sum - arr[i];
        Link *n = malloc(sizeof *n);
        n->data = i;
        n->next = 0;
        if (hm_get(arr[i],&node)) {
            Link *p;
            for (p = node->next; p != 0; node = p, p = p->next);
            node->next = n;
        }
        else {
            printf("setting...\n");
            hm_set(arr[i],n);
        }

        Link *res = 0;
        // if (hm_get(comp,&res))
    }
printf("foreach part...\n");
    hm_foreach(printlink,0);
}
