/* Tue Dec  8 10:02:03 PM IST 2026 */
/* By: Tia Nammour */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "dynamicarray.h"
#define VJN_STRINGVIEW_IMPLEMENTATION
#include "stringview.h"
#define VJN_STACK_IMPLEMENTATION
#include "stack.h"

typedef struct {
    unsigned int index, num;
} Pair;

int is_a_bracket_or_digit(int c) {
    return c == '[' || isdigit(c);
}
int is_opening_bracket(int c) {
    return c == '[';
}
// [ab3[cd]ef2[ab]]
// 0123456789012345
// I can define a struct that stores a pair of integers,
// the number preceding a '[' and the index of the latter.
int main(int argc, char *argv[])
{
    char *s = "xy[ab3[cd]ef2[ab]]lmn";
    StringView *arr = 0;
    StringView input = sv(s);
    Stack *sviews = init(input.len,sizeof(StringView));
    Stack *nums = init(input.len, sizeof(int));
    // sv_print(&input);
    // StringView temp;
    while (input.len > 0) {
        int num = 1;
        StringView temp = sv_chop_by_type(&input,is_opening_bracket);
        // process temp for digits, keeping in mind that a number not followed by
        // '[' is just a regular character.
        if (temp.len == 0) num = 1;
        else {
            if (isdigit(temp.data[temp.len-1])) {
                int i;
                for (i = 0; i < temp.len && !isdigit(temp.data[i]); i++);
                while (i < temp.len) {
                    num *= 10;
                    num += (temp.data[i++] - '0');
                }
                temp = sv_chop_by_type(&temp,isdigit);
            }
        }
        // sv_print(&temp);
        push(nums,num);
        push(sviews,temp);
    }
    printf("length(nums) = %ld, length(sviews) = %ld\n",
            stack_length(nums), stack_length(sviews));
    Stack *final = init(input.len,sizeof(StringView));
    if (final == 0) return 0;
    while (!stack_isempty(sviews)) {
        StringView temp;
        pop(sviews,&temp);
        // sv_print(&temp);
        int num;
        if (!pop(nums,&num)) num = 1;
        while (temp.len > 0) {
            StringView x = sv_chop_by_delim(&temp,']');
            // sv_print(&x);
            if (x.len > 0) {
                while(num-- > 0) {
                    printf("pushing x...\n");
                    sv_print(&x);
                    push(final,x);
                }
            }
            printf("length of final = %ld\n", stack_length(final));
        }
    }
    // printf("length of final = %ld\n", stack_length(final));
    while (!stack_isempty(final)) {
        StringView temp;
        pop(final,&temp);
        sv_print(&temp);
    }
}
