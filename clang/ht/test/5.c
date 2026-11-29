/* Sun Nov 29 12:55:20 PM IST 2026 */
/* By: vnammour */
#include <stdio.h>
#include <stdlib.h>
#define HASHMAP_IMPLEMENTATION
typedef struct {
    int key;
    int x,y;
} Pair;
#define LL_DATA_TYPE
typedef Pair *Type;
#include "../hashmap.h"
typedef struct Link {
    Pair *pair;
    struct Link *next;
} Link;

static void addfront(Link **head, Pair *p) {
    Link *n = (Link*) malloc(sizeof(Link));
    n->pair = p;
    n->next = *head;
    *head = n;
}
static void print_pair(int key, Pair *data, void *ctx) {
    (void) ctx;
    printf("Pair: key = %d, x = %d, y = %d\n",
            key, data->x, data->y);
}
static void accumulate_data(int key, Pair *data, void *ctx) {
    Link **list = (Link**) ctx;
    addfront(list,data);
}
static void clear_pair(int key, Pair *data, void *ctx) {
    (void)ctx;
    free(data);
}
int main(int argc, char *argv[])
{
    init(16);
    int i = 16;
    while (--i >= 0) {
        Pair *p = (Pair*) malloc(sizeof(Pair));
        p->key = i;
        p->x = rand()%16, p->y = rand()%16;
        set(i,p);
    }
    // foreach(print_pair,0);
    Link *link = 0;
    foreach(accumulate_data,&link);
    printf("\n\n");
    /*while (link != 0) {
        print_pair(link->pair->key,link->pair,0);
        link = link->next;
    }*/
    // foreach(clear_pair,0);
    while (link != 0) {
        print_pair(link->pair->key,link->pair,0);
        link = link->next;
    }
    printhashmap(0);
}
