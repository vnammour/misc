/* Sun Dec  6 02:12:45 AM IST 2026 */
/* By: Tia Nammour */
#include <stdio.h>
void swap(int *p, int *q) {
    int temp = *p;
    *p = *q, *q = temp;
}
int main(int argc, char *argv[])
{
    int arr[] = {-1,-2,0,0,0,0,1,12,0,3,4,0,0,15};
    int len = sizeof(arr)/sizeof(*arr);
    int *p = arr, *q = arr;
    while (q < arr + len) {
        while (p < arr + len && *p != 0) p++;
        q = p + 1;
        while (q < arr + len && *q == 0) q++;
        if (q < arr + len) swap(p++,q);
    }
    for (int i = 0; i < len; i++)
        printf("%d%c", arr[i], i == len - 1 ? '\n' : ',');
}
