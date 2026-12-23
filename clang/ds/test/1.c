/* Sun Nov 29 03:38:49 PM IST 2026 */
/* By: vnammour */
#include <stdio.h>
#define HASHMAP_IMPLEMENTATION
#include "../hashmap.h"
static void output(int key, int data, void *ctx) {
    (void)ctx;
    printf("key: %d, data: %d\n", key, data);
}
int main()
{
    int arr[] = {0,1,2,3,4,5};
    int len = (int)sizeof(arr)/sizeof(*arr);
    hm_init(2*len);
    for (int i = 0; i < len; i++)
        hm_set(i,10*arr[i]);

    hm_foreach(output,0);
}
