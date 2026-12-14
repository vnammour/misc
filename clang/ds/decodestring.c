/* Fri Dec 11 05:33:53 PM IST 2026 */
/* By: vnammour */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "stack.h"
typedef struct {
    int count;
    int offset;
} Packet;
// holder, curr, cap, needed
char *secure_capacity(char *s, size_t *capacity, size_t len, size_t needed) {
	if (*capacity < len + needed) {
        size_t new_cap = *capacity * 2 > len + needed ? *capacity * 2 : len + needed;
	    char *temp = realloc(s, new_cap);
        if (temp != NULL) {
            s = temp;
            *capacity = new_cap;
        }
	}
    return s;
}
void printpacket(Packet *p) {
    printf("count = %d\n", p->count);
    printf("offset = %d\n", p->offset);
}
char* decodeString(char* s) {
    size_t capacity = 1024;
    char *holder = malloc(capacity);
    *holder = '\0';
    char *curr = holder;
    char *p = s;
    size_t len = strlen(s);
    Packet *packets = 0;
    while (p < s + len) {
        if (isdigit(*p)) {
            int num = 0;
            while (isdigit(*p) && p < s + len) {
                num = num * 10 + (*p - '0');
                ++p;
            }
            Packet packet;
            packet.count = num;
            packet.offset = 0;
            stack_push(&packets,packet);
        } else if (*p == '[') {
            Packet packet;
            stack_pop(packets,&packet);
            char *t = ++p;
            size_t hlen = strlen(holder);
            size_t cap = p - t + 1;
            while (p < s + len && islower(*p)) ++p;
            holder = secure_capacity(holder,&capacity,hlen,cap);
            char *curr = holder + hlen;
            packet.offset = curr - holder;
            while (t < p) *curr++ = *t++;
            *curr = '\0';
            stack_push(&packets,packet);
        } else if (*p == ']') {
            ++p;
            Packet packet;
            stack_pop(packets,&packet);
            int hlen = strlen(holder);
            int len = hlen - packet.offset;
            int cap = packet.count * len + 1;
            holder = secure_capacity(holder,&capacity,hlen,cap);
            // printf("count = %d, packet.s = >%s<, cap = %d\n", packet.count, packet.s, cap);
            char *t, *u, *q;
            u = t = malloc(cap);
            while (packet.count-- > 0) {
                q = holder + packet.offset;
                while ((*t = *q)) ++t, ++q;
            }
            *t = '\0';
            q = u;
            char *h = holder + packet.offset;
            while (q < t) *h++ = *q++;
            *h = '\0';
            free(u);
        } else if (islower(*p)) {
            char *t = p;
            while (++p < s + len && islower(*p));
            int cap = p - t + 1;
            int hlen = strlen(holder);
            holder = secure_capacity(holder,&capacity,hlen,cap);
            char *q = holder + hlen;
            while (t < p) *q++ = *t++;
            *q = 0;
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
    return 0;
}
