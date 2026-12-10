/* Wed Dec  9 11:42:46 PM IST 2026 */
/* By: Tia Nammour */
#include <stdio.h>
#include <stdbool.h>
#include <ctype.h>
#define VJN_STACK_IMPLEMENTATION
#include "stack.h"
#include "dynamicarray.h"
int main(int argc, char *argv[])
{
    char *s = "xy3[ab3[cdef2[ab]]fyc]lmn";
    int len = input.len;
    Stack *nums = init(len, sizeof(int));
    push(nums,1);
    Stack *buf = init(len,sizeof(int));
    char *out = 0;
    bool done = false;
    char *p = s;
    while (!done) {
        int num = 0;
        for (; p < s + len && !isdigit(*p) && *p != '['; ++p);
        if (isdigit(*p)) {
            int start_index = p - s;
            while (p < s + len && isdigit(*p)) p++;
            if (p < s + len && *p == '[') {
                int end_index = p - s;
                for (; start_index < end_index; start_index++)
                    num = 10 * num + s[start_index] - '0';
                int prev = 1;
                if (top(nums,&prev)) num *= prev;
                push(nums,num);
            }
        }
        if (*p == '[') {
            int i = p - s;
            push(buf,i);
            ++p;
        }
        if (*p == ']') {
            int index;
            int end = p - s;
            pop(buf,&index);
            int count;
            pop(nums,&count);
            while (count-- > 0) {
                for (; index < end; ++index)
                    put(out,s[index]);
            }
        }
        if (p >= s + len) done = true;
    }
}
