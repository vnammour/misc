/* Fri Dec  4 03:11:39 PM IST 2026 */
/* By: vnammour */
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
typedef struct {
    size_t len, cap;
} Header;
static size_t num_allocs = 0;
#define INITIAL_CAPACITY 256
// #define length(arr) do { size_t len = ((Header*)arr-1)->len; return len; } while(0)
#define length(arr) (arr != 0 ? ((Header*)arr-1)->len : 0)
#define capacity(arr) (arr != 0 ? ((Header*)arr-1)->cap : 0)
#define put(arr,x)\
do {\
    Header *header = 0;\
    if (arr == 0) {\
        header = malloc(sizeof(*arr) * INITIAL_CAPACITY + sizeof *header);\
        if (header) {\
            header->len = 0, header->cap = INITIAL_CAPACITY;\
            arr = (void*)(header + 1); \
        } else {\
            fprintf(stderr,"error %d %s\n", errno, errno == ENOMEM ? "Out of memory" : "other");\
        }\
    } else {\
        header = (Header*)arr - 1;\
        if (header->len >= header->cap) {\
            size_t new_cap = 2 * header->cap;\
            header = realloc(header,sizeof(*arr) * new_cap + sizeof *header);\
            ++num_allocs;\
            if (header) {\
                header->cap = new_cap;\
                arr = (void*)(header+1);\
            } else {\
                fprintf(stderr,"error %d %s\n", errno, errno == ENOMEM ? "Out of memory" : "other");\
            }\
        }\
    }\
    if (header) arr[header->len++] = x;\
} while(0)

#define N 1000000
int main()
{
    int *nums = 0;
    for (int i = 0; i < N; i++)
        put(nums,rand()%N);
    // put(nums,10);
    // put(nums,12);
    // put(nums,1178);
    // put(nums,23244);
    // put(nums,232414);
    for (size_t i = 0; i < N/1000; i++) {
        size_t index = rand()%N;
        printf("nums[%zu] = %d\n", index, nums[index]);
    }
    printf("length = %zu, capacity = %zu\n", length(nums), capacity(nums));
    printf("num of reallocations = %zu\n", num_allocs);
}
