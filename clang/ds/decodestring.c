/* Fri Dec 11 05:33:53 PM IST 2026 */
/* By: vnammour */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#define VJN_STACK_IMPLEMENTATION
#include "stack.h"
typedef struct {
    int count;
    char *s;
} Packet;
// output, out, cap, needed
char *secure_capacity(char *s, char **p, size_t *cap, size_t needed) {
	if (s + *cap - *p < needed) {
	    int pos = *p - s;
	    char *temp = realloc(s, 2 * *cap);
        if (temp != NULL) {
            s = temp;
	        *p += pos;
            *cap *= 2;
        }
	}
    return s;
}
void printpacket(Packet *p) {
    printf("count = %d\n", p->count);
    printf(">%s<\n", p->s);
}
int main(int argc, char *argv[])
{
    // output string
    size_t capacity = 1024;
    char *holder = 0;
    char *output = malloc(capacity);
    char *out = output;
    char *s = "ab1[cd2[ef]gh]ij";
    char *p = s;
    size_t len = strlen(s);
    Stack *packets = init(len,sizeof(Packet));
    while (p < s + len) {
        if (isdigit(*p)) {
            int num = 0;
            while (isdigit(*p) && p < s + len) {
                num = num * 10 + (*p - '0');
                ++p;
            }
            Packet packet;
            packet.s = 0;
            packet.count = num;
            push(packets,packet);
        } else if (*p == '[') {
            Packet packet;
            pop(packets,&packet);
            char *t = ++p;
            while (p < s + len && islower(*p)) ++p;
            packet.s = malloc(p-t+1);
            char *q = packet.s;
            while (t < p) *q++ = *t++;
            *q = '\0';
            push(packets,packet);
        } else if (*p == ']') {
            ++p;
            Packet packet;
            pop(packets,&packet);
            int len = strlen(packet.s);
            int hlen = holder == 0 ? 0 : strlen(holder);
            int cap = packet.count * (len + hlen) + 1;
            char *str = malloc(cap);
            char *t = str;
            printf("count = %d, packet.s = >%s<, cap = %d\n", packet.count, packet.s, cap);
            while (packet.count-- > 0) {
                char *q = packet.s;
                while (*t = *q) ++t,++q;
                q = holder;
                while (q < holder + hlen)
                    *t++ = *q++;
            }
            *t = '\0';
            printf("str = >%s<\n", str);
            free(packet.s);
            packet.s = str;
            free(holder); holder = 0;
            if (stack_isempty(packets)) {
                output = secure_capacity(output,&out,&capacity,cap);
                strcpy(out,packet.s);
                out += strlen(packet.s);
                *out = '\0';
                free(packet.s);
            } else {
                holder = packet.s;
            }
        } else if (islower(*p)) {
            char *t = p;
            while (++p < s + len && islower(*p));
            int cap = p - t + 1;
            if (stack_isempty(packets)) {
                output = secure_capacity(output, &out, &capacity, cap);
                while (t < p) *out++ = *t++;
                *out = '\0';
            } else {
                int len = strlen(holder);
                char *temp = realloc(holder, strlen(holder) + cap);
                if (temp != NULL) holder = temp;
                char *q = holder + len;
                while (t < p) *q++ = *t++;
                *q = '\0';
            }
        }
    }
    *out = '\0';
    printf("out:\n");
    printf("%s\n", output);
}
