/* Tue Dec  8 12:49:41 PM IST 2026 */
/* By: vnammour */
#include <stdio.h>
typedef struct {
    int x,y;
} Point;
#define VJN_STACK_IMPLEMENTATION
#include "stack.h"
int main(int argc, char *argv[])
{
    const size_t count = 10;
    const size_t size = count * sizeof(Point);
    Stack *pts = init(size);
    Stack *nums = init(count * sizeof(int));
    Point *p = 0;
    for (int i = 0; i < count; i++) {
        push(nums,i);
        p = malloc(sizeof*p);
        p->x = i, p->y = -i;
        push(pts,p);
    }
    for (int i = 0; i < count; i++) {
        if (pop(pts,&p)) {
            printf("(%d,%d)\n", p->x,p->y);
            free(p);
        }
        int value;
        if (pop(nums,&value))
            printf("num = %d\n", value);
    }
}
    /*p = malloc(sizeof *p);
    p->x = 12, p->y = 20;
    push2(bufp,p);
    if (pop2(bufp,&p))
        printf("(%d,%d)\n", p->x,p->y);
    */
