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
int main(int argc, char *argv[])
{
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
            *t = '\0';
        } else if (*p == ']') {
            Packet packet;
            pop(packets,&packet);

        } else if (islower(*p)) {
            char *t = p;
            Packet packet;
            while (++p < s + len && islower(*p));
            packet.s = malloc(p-t+1);
            char *q = packet.s;
            while (t < p) *q++ = *t++;
            *q = '\0';
            push(packets,packet);
        }
    }
}
