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
// holder, curr, cap, needed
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
char* decodeString(char* s) {
}
int main(int argc, char *argv[])
{
    // output string
    size_t capacity = 1024;
    char *holder = malloc(capacity);
    char *curr = holder;
    char *s = "ab2[cd2[ef]xy]gh";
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
            packet.count = num;
            packet.s = 0;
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
            int hlen = curr == 0 ? 0 : strlen(curr);
            int cap = packet.count * (len + hlen) + 1;
            holder = secure_capacity(holder,&curr,&capacity,cap);
            printf("count = %d, packet.s = >%s<, cap = %d\n", packet.count, packet.s, cap);
            char *t, *u, *q;
            if (stack_isempty(packets)) {
                // I want to use packet.s to prepare string
                u = t = malloc(cap);
                while (packet.count-- > 0) {
                    q = packet.s;
                    while ((*t = *q)) ++t, ++q;
                    q = curr;
                    while ((*t = *q)) ++t, ++q;
                }
                *t = '\0';
                char *q = u;
                while (q < t) *curr++ = *q++;
                *curr = '\0';
                free(u);
            } else {
	            t = curr;
	            while (packet.count-- > 0) {
	                q = packet.s;
	                while ((*t = *q)) ++t,++q;
	            }
	            *t = '\0';
            }
            free(packet.s);
            // if (stack_isempty(packets)) curr = t;
        } else if (islower(*p)) {
            char *t = p;
            while (++p < s + len && islower(*p));
            int cap = p - t + 1;
            holder = secure_capacity(holder,&curr,&capacity,cap);
            char *q = curr + strlen(curr);
            while (t < p) *q++ = *t++;
            *q = 0;
            if (stack_isempty(packets)) curr = q;
        }
    }
    printf("%s\n", holder);
}
