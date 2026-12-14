/* Fri Dec 11 05:33:53 PM IST 2026 */
/* By: vnammour */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
// #define VJN_STACK_IMPLEMENTATION
#include "stack.h"
typedef struct {
    int count;
    char *s;
} Packet;
// holder, curr, cap, needed
char *secure_capacity(char *s, char **p, size_t *cap, size_t needed) {
	if (s + *cap - *p < needed) {
	    int pos = *p - s;
        size_t twice = *cap * 2;
        size_t new_cap = twice > needed ? twice : pos + needed;
	    char *temp = realloc(s, new_cap);
        if (temp != NULL) {
            s = temp;
            *p = s + pos;
	        // *p += pos;
            *cap = new_cap;
            // *cap *= 2;
        }
	}
    return s;
}
void printpacket(Packet *p) {
    printf("count = %d\n", p->count);
    printf(">%s<\n", p->s);
}
char* decodeString(char* s) {
    size_t capacity = 1024;
    char *holder = malloc(capacity);
    *holder = '\0';
    char *curr = holder;
    char *p = s;
    size_t len = strlen(s);
    Packet *packets = 0;//init(len,sizeof(Packet));
    while (p < s + len) {
        if (isdigit(*p)) {
            int num = 0;
            while (isdigit(*p) && p < s + len) {
                num = num * 10 + (*p - '0');
                ++p;
            }
            Packet packet;
            packet.count = num;
            packet.s = 0;
            stack_push(&packets,packet);
        } else if (*p == '[') {
            Packet packet;
            stack_pop(packets,&packet);
            char *t = ++p;
            while (p < s + len && islower(*p)) ++p;
            packet.s = malloc(p-t+1);
            char *q = packet.s;
            while (t < p) *q++ = *t++;
            *q = '\0';
            stack_push(&packets,packet);
        } else if (*p == ']') {
            ++p;
            Packet packet;
            stack_pop(packets,&packet);
            int len = strlen(packet.s);
            int hlen = curr == 0 ? 0 : strlen(curr);
            int cap = packet.count * (len + hlen) + 1;
            holder = secure_capacity(holder,&curr,&capacity,cap);
            // printf("count = %d, packet.s = >%s<, cap = %d\n", packet.count, packet.s, cap);
            char *t, *u, *q;
            u = t = malloc(cap);
            while (packet.count-- > 0) {
                q = packet.s;
                while ((*t = *q)) ++t, ++q;
                q = curr;
                while ((*t = *q)) ++t, ++q;
            }
            *t = '\0';
            q = u;
            char *h = curr;
            while (q < t) *h++ = *q++;
            *h = '\0';
            free(u);
            free(packet.s);
            if (stack_isempty(packets)) curr = h;
        } else if (islower(*p)) {
            char *t = p;
            while (++p < s + len && islower(*p));
            size_t curr_len = strlen(curr);
            int cap = curr_len + p - t + 1;
            holder = secure_capacity(holder,&curr,&capacity,cap);
            char *q = curr + curr_len;
            while (t < p) *q++ = *t++;
            *q = 0;
            if (stack_isempty(packets)) curr = q;
        }
    }
    stack_free(&packets);
    return holder;
}
int main(int argc, char *argv[])
{
    char *s = "2[2[a]2[b]]";
    char *output = decodeString(s);
    printf("%s\n", output);
    return 0;
    s = "ab2[cd2[ef]xy]gh";
    output = decodeString(s);
    printf("%s\n", output);
    s = "z";
    output = decodeString(s);
    printf("%s\n", output);
    s = "ab2[c3[d]e]f";
    output = decodeString(s);
    printf("%s\n", output);
    s = "10[a]";
    output = decodeString(s);
    printf("%s\n", output);
    s = "3[a2[c]]";
    output = decodeString(s);
    printf("%s\n", output);
    s = "3[a2[c]]";
    output = decodeString(s);
    printf("%s\n", output);
    s = "xy2[a2[b2[c2[d]]]]ghi";
    output = decodeString(s);
    printf("%s\n", output);
}
