/* Wed Dec  9 07:44:52 PM IST 2026 */
/* By: vnammour */
#include <stdio.h>
#include <string.h>
#define VJN_STACK_IMPLEMENTATION
#include "../stack.h"
#define VJN_STRINGVIEW_IMPLEMENTATION
#include "../stringview.h"
int main(int argc, char *argv[])
{
    char *str = "a,b,c,d,e,f";
    size_t len = strlen(str);
    printf("len = %ld\n", len);
    StringView s = sv(str);
    Stack *one = init(len,sizeof(StringView));
    Stack *nums = init(len,sizeof(int));
    // Stack *two = init(len,sizeof(char));
    // Stack *three = init(len,sizeof(char));
    int i = 0;
    while (s.len > 0) {
        StringView x = sv_chop_by_delim(&s,',');
        sv_print_opt(&x,"|","|\t");
        sv_print_opt(&s,"|","|\n");
        push(one,x);
        push(nums,i);
        i++;
        // push(two,x);
        // push(three,x);
    }
    return 0;
    /*while (!stack_isempty(two)) {
        StringView x;
        // pop(one,&x);
        // sv_print(&x);
        // pop(two,&x);
        // sv_print(&x);
        // pop(three,&x);
        // sv_print(&x);
    }*/
}
