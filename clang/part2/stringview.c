/* Mon Dec  7 07:09:03 PM IST 2026 */
/* By: Tia Nammour */
#include <stdio.h>
#include <string.h>
#include <ctype.h>
typedef struct {
    unsigned int len;
    const char *data;
} StringView;
#define SV_Fmt "%.*s"
#define SV_Arg(s) (s).len,(s).data
#define sv_print(s) sv_print_opt(s,"\n")
StringView sv(const char *s) {
    return (StringView) {.len = strlen(s), .data = s,};
}
void sv_trim_left(StringView *s) {
    while (s->len > 0 && isspace(s->data[0])) s->len--,s->data++;
}
void sv_trim_right(StringView *s) {
    while (s->len > 0 && isspace(s->data[s->len-1])) s->len--;
}
void sv_trim(StringView *s) {
    sv_trim_left(s);
    sv_trim_right(s);
}
void sv_chop_left(StringView *s, size_t n) {
    if (n > s->len) n = s->len;
    s->len -= n;
    s->data += n;
}
void sv_chop_right(StringView *s, size_t n) {
    if (n > s->len) n = s->len;
    s->len -= n;
}
StringView sv_chop_by_delim(StringView *sv, char delim) {
    size_t len = sv->len;
    const char *p = sv->data;
    while (sv->len > 0 && sv->data[0] != delim) sv->len--, sv->data++;
    StringView ret = {.len = len-sv->len, .data = p};
    if (sv->len > 0 && sv->data[0] == delim) sv->len--, sv->data++;
    return ret;
}
StringView sv_chop_by_type(StringView *sv, int (*f)(int)) {
    size_t len = sv->len;
    const char *p = sv->data;
    while (sv->len > 0 && !f(sv->data[0])) sv->len--, sv->data++;
    StringView ret = {.len = len - sv->len, .data = p};
    if (sv->len > 0 && f(sv->data[0])) sv->len--, sv->data++;
    return ret;
}
void sv_print_opt(StringView *s, char *optional) {
    printf(SV_Fmt"%s", SV_Arg(*s),optional != 0 ? optional : "");
}
int main()
{
    size_t capacity = 1024 * 1024;
    char buffer[capacity];
    FILE *fp = fopen(__FILE__,"r");
    if (fp == 0) return 1;
    size_t size = fread(buffer, sizeof(*buffer),capacity-1,fp);
    buffer[size] = '\0';
    StringView s = sv(buffer);
    sv_trim(&s);
    while (s.len > 0) {
        StringView lines = sv_chop_by_delim(&s,'\n');
        sv_print(&lines);
        // StringView words = sv_chop_by_type(&s,isspace);
        // sv_trim(&words);
        // if (words.len > 0) sv_print(&words);
    }
    return 0;
}
