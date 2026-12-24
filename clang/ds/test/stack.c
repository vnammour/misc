/* Tue Dec  8 12:49:41 PM IST 2026 */
/* By: vnammour */
#include <stdio.h>
typedef struct {
    int x,y;
} Point;
#define VJN_STACK_IMPLEMENTATION
#include "../stack.h"
int main(int argc, char *argv[])
{
    const size_t count = 10;
    Stack *pts = init(count,sizeof(Point));
    Stack *nums = init(count,sizeof(int));
    Point *p = 0;
    for (int i = 0; i < count/2; i++) {
        push(nums,i);
        p = malloc(sizeof*p);
        p->x = i, p->y = -i;
        push(pts,p);
    }
    printf("len(nums) = %ld, len(pts) = %ld\n", stack_length(nums), stack_length(pts));
    printf("cap(nums) = %ld, cap(pts) = %ld\n", stack_capacity(nums), stack_capacity(pts));
    for (int i = 0; i < count/2; i++) {
        if (pop(pts,&p)) {
            printf("(%d,%d)\n", p->x,p->y);
            free(p);
        }
        int value;
        if (pop(nums,&value))
            printf("num = %d\n", value);
    }
    if (top(pts,&p)) printf("(%d,%d)\n", p->x,p->y);
    int value;
    if (top(nums,&value)) printf("num = %d\n", value);
    printf("isempty(pts) = %d, isempty(nums) = %d\n",
            stack_isempty(pts), stack_isempty(nums));
    free(pts); pts = NULL;
    free(nums); nums = NULL;
    printf("isempty(pts) = %d, isempty(nums) = %d\n",
            stack_isempty(pts), stack_isempty(nums));
    Stack *strings = init(2,sizeof(char*));
    const char *s = 0;
    push(strings,(s  ="one"));
    push(strings,(s = "two"));
    if (top(strings,&s)) printf(">%s<\n", s);
    pop(strings,&s);printf(">%s<\n", s);
    pop(strings,&s);printf(">%s<\n", s);
    if (pop(strings,&s))printf(">%s<\n", s);
    printf("isempty(strings) = %d\n", stack_isempty(strings));
    free(strings); strings = NULL;
}
