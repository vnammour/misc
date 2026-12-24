/* Wed Dec  9 04:12:22 AM IST 2026 */
/* By: Tia Nammour */
#include <stdio.h>
#include "../dynamicarray.h"
#define VJN_STRINGVIEW_IMPLEMENTATION
#include "../stringview.h"
int main(int argc, char *argv[])
{
    StringView *sv_arr = 0;
    StringView a = sv("abc");
    StringView b = sv("bcd");
    StringView d = sv("def");
    put(sv_arr,a);
    put(sv_arr,b);
    put(sv_arr,d);
    for (int i = 0; i < da_length(sv_arr); i++)
        sv_print(sv_arr+i);
}
