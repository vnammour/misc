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
void printpacket(Packet *p) {
    printf("a = %d, b = %d, c = %d\n", p->a, p->b, p->c);
    printf("repeat = %d\n", p->repeat);
    printf("%s\n", p->sp != 0 ? p->sp : "NULL");
}
int main(int argc, char *argv[])
{
    // char *input = "xy3[ab3[cdef2[ab]fx]fyc]lmn";
    // char *input = "[ab3[cd2[ef]lm]xy]";
    char *s = "ab[victor]3[cd2[ef]ab]xy";
    char *p = s;
    size_t len = strlen(s);
    if (len == 0) return 0;
    Stack *packets = init(len, sizeof(Packet));
    Stack *processed = init(len, sizeof(Packet));
    // get prefix if any
    char *prefix = 0;
    while (p < s + len && *p != '[' && !isdigit(*p)) ++p;
    if (p != s) {
        prefix = malloc(p - s +1);
        char *q = prefix;
        for (char *t = s; t < p && (*q = *t); t++, q++);
        *q = 0;
    }
    // get suffix if any
    char *suffix = 0;
    p = s + len - 1;
    int i = 0;
    while (p > s && *p != ']') --p, ++i;
    ++p;
    if (p < s + len) {
        len = p - s;
        suffix = malloc(i+1);
        char *q = suffix;
        while ((*q++ = *p++));
    }
    if (prefix != 0) printf("%s\n", prefix);
    p = s;
    while (p < s + len) {
        if (isdigit(*p)) {
            Packet k;
            k.a = p - s;
            k.sp = 0;
            k.repeat = 0;
            char *t = p;
            while (isdigit(*++p) && p < s + len);
            for (; t < p; t++)
                k.repeat = k.repeat * 10 + (*t - '0');
            push(packets,k);
            continue;
        } else if (*p == '[') {
            Packet k;
            pop(packets,&k);
            k.b = p - s;
            push(packets,k);
        } else if (*p == ']') {
            Packet curr;
            pop(packets,&curr);
            printf("curr: ");
            printpacket(&curr);
            bool isnested = !stack_isempty(packets);
            if (isnested) {
                if (curr.sp != 0) {
                    Packet prev;
                    pop(packets,&prev);
                    prev.c = p - s;
                    printf("prev: ");
                    printpacket(&prev);
                    int cap = 0;
                    cap += curr.a - prev.b - 1;
                    cap += strlen(curr.sp);
                    cap += prev.c - curr.c - 1;
                    ++cap;
                    printf("cap = %d\n", cap);
                    cap *= prev.repeat;
                    prev.sp = malloc(cap);
                    char *t = prev.sp;
                    while (prev.repeat-- > 0) {
                        char *q = s + prev.b + 1;
                        while (q < s + curr.a)
                            *t++ = *q++;
                        q = curr.sp;
                        while ((*t++ = *q++));
                        --t;
                        q = s + curr.c + 1;
                        while (q < s + prev.c)
                            *t++ = *q++;
                    }
                    *t = 0;
                    free(curr.sp);
                    push(packets,prev);
                } else {
                    curr.c = p - s;
                    curr.sp = malloc(curr.repeat * (curr.c - curr.b - 1) + 1);
	                char *t = curr.sp;
                    // printf("curr.repeat = %d\n", curr.repeat);
	                while (curr.repeat-- > 0) {
	                    char *q = s + curr.b + 1;
	                    while (q < s + curr.c) *t++ = *q++;
	                }
	                *t = 0;
	                printf("%s\n", curr.sp);
	                push(packets,curr);
                }
            }
            else { // not a nexted expression
                // Stack *target = curr.sp == 0 ? packets : processed;
            }
        }
        ++p;
    }
            // pop(packets,&prev);
            // int plen = prev.sp != 0 ? strlen(prev.sp) : 0;
            // k.sp = malloc(k.repeat * (k.c - k.b - 1 + plen) + 1);
    Packet out;
    while (!stack_isempty(packets)) {
        pop(packets,&out);
        printf(">%s<\n", out.sp);
    }
    if (suffix != 0) printf("%s\n", suffix);
    return 0;
}
