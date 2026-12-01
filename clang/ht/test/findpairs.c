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
    printf("[%d%s
}
int main(int argc, char *argv[])
{
    int arr[] = {4,4};//5,8,10,13,-1,0,4,5,10,13};
    int len = (int) sizeof(arr)/sizeof(*arr);
    int sum = 9;
    hm_init(16);
    Link **node = malloc(sizeof *node);
    for (int i = 0; i < len; i++) {
        int comp = sum - arr[i];
        Link *n = malloc(sizeof *n);
        n->data = i;
        n->next = 0;
        if (hm_get(arr[i],node)) {
            printf("getting...\n");
            while (*node) node = &(*node)->next;
            *node = n;
        }
        else {
            printf("setting...\n");
            hm_set(arr[i],n);
        }
    }
    hm_foreach(printlink,0);
}
