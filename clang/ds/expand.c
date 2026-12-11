/* Wed Dec  9 11:42:46 PM IST 2026 */
/* By: Tia Nammour */
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#define VJN_STACK_IMPLEMENTATION
#include "stack.h"
typedef struct {
    int a, b, c;
    int repeat;
    char *sp;
} Packet;
int main(int argc, char *argv[])
{
    // char *input = "xy3[ab3[cdef2[ab]fx]fyc]lmn";
    // char *input = "[ab3[cd2[ef]lm]xy]";
    char *s = "2[ab2[xy]c]";
    char *p = s;
    size_t len = strlen(s);
    Stack *packets = init(len, sizeof(Packet));
    // get prefix part
    char *prefix = 0;
    while (p < s + len && *p != '[' && !isdigit(*p)) ++p;
    if (p != s) {
        prefix = malloc(p - s +1);
        char *q = prefix;
        for (char *t = s; t < p && (*q = *t); t++, q++);
        *q = 0;
    }
    while (p < s + len) {
        // Packet k = {.a = -1, .b = -1, .c = -1, .sp = 0};
        if (isdigit(*p)) {
            Packet k;
            k.a = p - s;
            int count = 0;
            char *t = p;
            while (isdigit(*++p) && p < s + len);
            for (; t < p; t++)
                count = count * 10 + (*t - '0');
            k.repeat = count;
            push(packets,k);
        }
        if (*p == '[') {
            Packet k;
            top(packets,&k);
            k.b = p - s;
            push(packets,k);
        } else if (*p == ']') {
            Packet k;
            pop(packets,&k);
            k.c = p - s;
            Packet prev;
            // if (stack_length(packets) > 1) {
                pop(packets,&prev);
            // }
            int plen = prev.sp != 0 ? strlen(prev.sp) : 0;
            k.sp = malloc(k.repeat * (k.c - k.b - 1 + plen) + 1);
            int repeat = k.repeat;
            int i = 0;
            char *t = k.sp;
            while (repeat-- > 0) {
                if (prev.sp != 0) {
                    char *q = s + k.b + 1;
                    while (q < s + prev.a) *t++ = *q++;
                    strncpy(t,prev.sp,plen);
                    t += plen;
                    q = s + prev.c + 1;
                    while(q < s + k.c) *t++ = *q++;
                } else {
                    char *q = s + k.b + 1;
                    while (q < s + k.c) *t++ = *q++;
                }
                printf("%s\n", k.sp);
            }
            *t = 0;
            push(packets,k);
        }
        ++p;
    }
    Packet out;
    pop(packets,&out);
    printf(">%s<\n", out.sp);
    return 0;
}
