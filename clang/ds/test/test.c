/* Sun Dec 13 02:04:39 PM IST 2026 */
/* By: vnammour */
#include <stdio.h>
#include <stddef.h>
#include "stack.h"
int main(int argc, char *argv[])
{
    int *nums = 0;
    char *str[] = {"zero", "one", "two", "three", "four", "five"};
    char **s = 0;
    float *decimals = 0;
    char *alpha = 0;
    size_t n = sizeof(str)/sizeof(*str);
    for (int i = 0; i < n; i++) {
        stack_push(&nums,i);
        stack_push(&s,str[i]);
        stack_push(&decimals, i+0.2);
        stack_push(&alpha,'a' + i);
    }
    int num;
    char *word;
    float value;
    char letter;

    for (int i = 0; i < n; i++) {
        stack_pop(nums,&num);
        stack_pop(decimals,&value);
        stack_pop(s,&word);
        stack_pop(alpha,&letter);
        printf("%d\t%f\t%c\t%s\n", num, value, letter, word);
    }
}
