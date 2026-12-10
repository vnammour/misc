/* Wed Dec  9 11:42:46 PM IST 2026 */
/* By: Tia Nammour */
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#define VJN_STACK_IMPLEMENTATION
#include "stack.h"
typedef struct {
    int index,count,len;
} Pair;
int main(int argc, char *argv[])
{
    char *s = "xy3[ab3[cdef2[ab]fx]fyc]lmn";
    size_t len = strlen(s);
    Stack *pairs = init(len, sizeof(Pair));
    Stack *buf = init(len,sizeof(char*));
    char *p = s;
    int pre_index = 0, post_index = 0;
    char *pre = malloc(sizeof(char) * len);
    char *post = malloc(sizeof(char) * len);
    bool done = false;
    /*while (!done) {
        for (; p < s + len && !isdigit(*p) && *p != '['; p++);
        if (p < s + len && isdigit(*p)) {
            char *t = p+1;
            while (t < s + len && *t != '[') t++;
            if (t[-1] != '[') p = t[-1];
        }
    }*/
    while (p < s + len) {
        int num = 0;
        if (isdigit(*p) || *p == '[') {
            int start_index = p - s;
            while (isdigit(*p) && ++p < s + len);
            if (p < s + len && *p == '[') {
                int end_index = p - s;
                for (; start_index < end_index; start_index++)
                    num = 10 * num + s[start_index] - '0';
                Pair pair = {.index = p-s, .count = num, .len = 0};
                push(pairs,pair);
            }
            ++p;
        }
        if (*p == ']') {
            Pair pair;
            char *pstr = 0;
            int plen = 0;
            if (pop(buf,&pstr)) plen = strlen(pstr);
            if (pop(pairs,&pair)) {
                pair.len = p - s - pair.index - 1;
                int cap = pair.len * pair.count + 1 + plen;
                char *str = malloc(sizeof(char) * cap);
                int i = 0;
                while (pair.count-- > 0) {
                    char *t = p - pair.len;
                    while (i < cap)
                        str[i++] = *t++;
                }
                if (pstr != 0)
                    for (int j = 0; i < plen; j++)
                        str[i++] = pstr[j];
                str[i] = '\0';
                push(buf,str);
                if (pstr) free(pstr);
            }
        }
        if (stack_isempty(pairs)) {
            if (stack_isempty(buf)) {
                pre[pre_index++] = *p;
            } else {
                pre[post_index++] = *p;
            }
        }
        ++p;
    }
    while (!stack_isempty(buf)) {
        char *str = 0;
        if (pop(buf,&str)) {
            printf(">%s<\n", str);
        }
    }
}
