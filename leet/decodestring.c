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
// holder, current capacity, strlen(holder), needed
char *secure_capacity(char *s, size_t *capacity, size_t len, size_t needed) {
	if (*capacity < len + needed) {
        size_t new_cap = *capacity * 2 > len + needed ? *capacity * 2 : len + needed;
	    char *temp = realloc(s, new_cap);
        if (temp != NULL) {
            s = temp;
            *capacity = new_cap;
        } else {
            // signal out of memory and exit(1)
        }
	}
    return s;
}
/*void printpacket(Packet *p) {
    printf("count = %d\n", p->count);
    printf("offset = %d\n", p->offset);
}*/
char* decodeString(char* s) {
    size_t capacity = 64;
    char *holder = malloc(capacity);
    *holder = '\0';
    char *p = s;
    size_t len = strlen(s);
    size_t hlen = 0;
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
            ++p;
            Packet packet;
            stack_pop(packets,&packet);
            packet.offset = hlen;
            stack_push(&packets,packet);
        } else if (*p == ']') {
            ++p;
            Packet packet;
            stack_pop(packets,&packet);
            size_t unit_len = hlen - packet.offset;
            size_t total_len = packet.count * unit_len;
            size_t copied = unit_len;
            char *src = holder + packet.offset;
            while (copied * 2 < total_len) {
                memcpy(src + copied, src, copied);
                copied *= 2;
            }
            if (copied < total_len)
                memcpy(src + copied, src, total_len - copied);
            hlen += total_len - unit_len;
            holder[hlen] = '\0';
            /*size_t len = hlen - packet.offset;
            size_t cap = --packet.count * len + 1;
            holder = secure_capacity(holder,&capacity,hlen,cap);
            //void memcpy(dest,src,n)
            char *dest = holder + hlen;
            char *src = holder + packet.offset;
            size_t n = hlen - packet.offset;
            hlen += packet.count * n;
            while (packet.count-- > 0) {
                memcpy(dest,src,n);
                src = dest, dest += n;
            }
            holder[hlen] = '\0';*/
        } else if (islower(*p)) {
            char *t = p;
            while (++p < s + len && islower(*p));
            size_t len = p - t;
            holder = secure_capacity(holder,&capacity,hlen,len + 1);
            memcpy(holder+hlen,t,len);
            hlen += len;
            holder[hlen] = '\0';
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
    free(output);
    s = "ab2[cd2[ef]xy]gh";
    output = decodeString(s);
    printf("%s\n", output);
    free(output);
    s = "z";
    output = decodeString(s);
    printf("%s\n", output);
    free(output);
    s = "ab2[c3[d]e]f";
    output = decodeString(s);
    printf("%s\n", output);
    free(output);
    s = "10[a]";
    output = decodeString(s);
    printf("%s\n", output);
    free(output);
    s = "3[a2[c]]";
    output = decodeString(s);
    printf("%s\n", output);
    free(output);
    s = "3[a2[c]]";
    output = decodeString(s);
    printf("%s\n", output);
    free(output);
    s = "xy2[a2[b2[c2[d]]]]ghi";
    output = decodeString(s);
    printf("%s\n", output);
    free(output);
    return 0;
}
