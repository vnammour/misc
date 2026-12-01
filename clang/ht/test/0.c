/* Fri Nov 27 08:42:34 PM IST 2026 */
/* By: vnammour */
#include <stdio.h>
#include <stdlib.h>
#define LL_DATA_TYPE struct LLNode*
#define HASHMAP_IMPLEMENTATION
#include "../hashmap.h"
#define min(a,b) (a) < (b) ? (a) : (b)
#define max(a,b) (a) > (b) ? (a) : (b)
void output(LLNode *list, int index) {
    while (list != 0 && list->key != index) {
        printf("(%d,%d)%c", min(index,list->key), max(index,list->key),
                list->next == 0 ? '\n' : ',');
        list = list->next;
    }
}
void printnode(LLNode *list) {
    while (list != 0) {
        printf("%d->",list->key);
        list = list->next;
    }
    printf("nil");
}
int main()
{
    int arr[] = {0,10,11,12,13,10,10,11,22};
    int len = sizeof(arr)/sizeof(*arr);
    hm_init(16);
    int sum = 22;
    for (int i = 0; i < len; i++) {
        int comp = sum - arr[i];
        LLNode *list = 0;
        if (hm_get(arr[i],&list)) {
            list = ll_push_back(list,i,0);
        } else {
            list = ll_push_front(list,i,0);
            hm_set(arr[i],list);
        }
        LLNode *existing = 0;
        if (hm_get(comp,&existing))
            output(existing,i);
    }
    printf("\n");
    hm_print(printnode);
}
