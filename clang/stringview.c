/* Sat Dec  5 02:37:18 PM IST 2026 */
/* By: vnammour */
#include <stdio.h>
#include <string.h>
#include <ctype.h>
typedef struct {
    const char *data;
    size_t len;
} StringView;

StringView init(const char *str) {
    return (StringView){
        .data = str,
        .len = strlen(str),
    };
}
void sv_chop_left(StringView *sv, size_t n) {
    if (n > sv->len) n = sv->len;
    sv->len -= n;
    sv->data += n;
}
void sv_chop_right(StringView *sv, size_t n) {
    if (n > sv->len) n = sv->len;
    sv->len -= n;
}
void sv_trim_left(StringView *sv) {
    if (sv->len == 0) return;
    while (isspace(*(sv->data))) sv->data++, sv->len--;
    // or
    // while (sv->len > 0 && isspace(sv->data[0]))
    //     sv_chop_left(sv,1);
}
void sv_trim_right(StringView *sv) {
    while(sv->len > 0 && isspace(sv->data[sv->len-1]))
        sv_chop_right(sv,1);
    /*const char *p = sv->data + sv->len;
    if (p > sv->data && *p == 0) --p;
    while (p >= sv->data && *p && isspace(*p)) p--,sv->len--;*/
}
void sv_trim(StringView *sv) {
    sv_trim_left(sv);
    sv_trim_right(sv);
}
int main(int argc, char *argv[])
{
    const char *str = "        hello, world!         ";
    StringView sv = init(str);
    sv_trim(&sv);
    printf("%.*s\n", sv.len,sv.data);
    sv_chop_left(&sv,2);
    printf("%.*s\n", sv.len,sv.data);
    sv_chop_right(&sv,3);
    printf("%.*s\n", sv.len,sv.data);
}
