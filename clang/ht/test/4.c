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

static void print_entry(int key, Type value, void *ctx) {
    (void)ctx;
    printf("key = %d -> value = %d\n", key, value);
}
static void accumulate_above(int key, Type value, void *ctx) {
    (void) key;
    FilterStats *stats = (FilterStats *)ctx;
    if (value >= stats->min_val) {
        stats->count++;
        stats->sum += value;
    }
}
int main(int argc, char *argv[])
{
    init(16);
    set(10,5);
    set(25,12);
    set(-3,20);
    set(42,3);

    // Print all entries without needing context
    foreach(print_entry,NULL);

    // Pass local struct address to aggregate matching values
    FilterStats stats = {.min_val = 10, .count = 0, .sum = 0 };
    foreach(accumulate_above,&stats);
    printf("\nEntries >= %d: count = %d, sum = %ld\n",
            stats.min_val, stats.count, stats.sum);
}
