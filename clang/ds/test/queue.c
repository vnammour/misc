/* Thu Dec 24 01:20:00 PM IST 2026 */
/* By: vnammour */
#include <stdio.h>
#include <stddef.h>
#include "../queue.h"
int main(int argc, char *argv[])
{
    int *queue = NULL;
    char *cqueue = NULL;
    char **str_queue = NULL;
    char *str[] = {"zero","one","two","three", "four", "five"};
    size_t len = sizeof(str)/sizeof(*str);
    for (int i = 0; i < len; i++) {
        queue_enqueue(&queue,i);
        queue_enqueue(&str_queue,str[i]);
        queue_enqueue(&cqueue,'a' + i);
    }
    int value;
    char *str_value = NULL;
    char c;
    while (!queue_isempty(queue)) {
        queue_dequeue(cqueue,&c);
        queue_dequeue(queue,&value);
        queue_dequeue(str_queue,&str_value);
        printf("%c\n", c);
        printf("%d\n", value);
        printf("%s\n", str_value);
    }
    queue_free(&queue);
    queue_free(&str_queue);
}
