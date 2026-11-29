/* Sun Nov 29 12:48:36 AM IST 2026 */
/* By: Tia Nammour */
#include <stdio.h>
#define HASHMAP_IMPLEMENTATION
#include "../hashmap.h"
typedef struct {
    int min_val;
    int count;
    long sum;
} FilterStats;

void print_entry(int key, Type value, void *ctx) {
    (void)ctx;
    printf("key = %d -> value = %d\n", key, value);
}
int main(int argc, char *argv[])
{
    init(16);
    set(10,5);
    set(25,12);
    set(-3,20);
    set(42,3);

    foreach(print_entry,NULL);
}
