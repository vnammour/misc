/* Wed Dec  2 12:20:12 AM IST 2026 */
/* By: Tia Nammour */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
typedef struct {
    size_t count;
    size_t capacity;
} Header;

// trick: storing all of the metadata of the array before the start of the array.
int *arr_init(size_t init_capacity) {
    Header *header = malloc(sizeof(int) * init_capacity + sizeof *header);
    header->count = 0, header->capacity = init_capacity;
    return (int*)(header + 1);
}

#define INIT_CAPACITY 1
#define arr_free(arr) free((Header*)(arr)-1)
#define arr_push(arr,x)                                                             \
    do {                                                                            \
        if (arr == NULL) {                                                          \
            Header *header = malloc(sizeof(*arr) * INIT_CAPACITY + sizeof *header); \
            header->count = 0, header->capacity = INIT_CAPACITY;                    \
            arr = (void*)(header + 1);                                              \
        }                                                                           \
	    Header *header = (Header*)(arr)-1;                                              \
        if (header->count >= header->capacity) {                                      \
            header->capacity *= 2;  \
            header = realloc(header, sizeof(*arr)*header->capacity + sizeof *header); \
            arr = (void*)(header + 1);  \
        }                                                                               \
	    arr[header->count++] = x;                                                       \
    } while(0)
/*void arr_push(int *arr, int x) {
    Header *header = (Header*)arr-1; // vs (Header*)(arr-1) !!
    // if (header->count >= header->capacity) {
    // }
    assert(header->count < header->capacity);
    arr[header->count++] = x;
}*/

#define arr_len(arr) ((Header*)(arr) - 1)->count

int main() {
    float *numbers = NULL;
    arr_push(numbers,69);
    arr_push(numbers,420);
    arr_push(numbers,1337);
    arr_push(numbers,80085);
    for (int i = 0; i < arr_len(numbers); i++)
        printf("%f\n", numbers[i]);
    return 0;
}

/*int main() {
    int *numbers;
    // in memory, pointer returned by malloc is pointing to a slice that has header then numbers.
    Header *header = malloc(sizeof(*numbers) * initial_capacity + sizeof(Header));
    // adding one to header, offsets it by the size of the type it is pointing at, in this case, header.
    // By adding 1 to header, I instantly find base of the numbers segment.
    header->count = 0, header->capacity = initial_capacity;
    numbers = (int*)(header + 1);
}*/
