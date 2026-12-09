/* Wed Dec  9 12:41:29 AM IST 2026 */
/* By: Tia Nammour */
#ifndef STRINGVIEW_H
#define STRINGVIEW_H
#include <stdio.h>
#include <string.h>
#include <ctype.h>
typedef struct {
    unsigned int len;
    const char *data;
} StringView;
#define SV_Fmt "%.*s"
#define SV_Arg(s) (s).len,(s).data
#define sv_print(s) sv_print_opt(s,0,"\n")
StringView sv(const char *s);
void sv_trim_left(StringView *s);
void sv_trim_right(StringView *s);
void sv_trim(StringView *s);
void sv_chop_left(StringView *s, size_t n);
void sv_chop_right(StringView *s, size_t n);
StringView sv_chop_by_delim(StringView *sv, char delim);
StringView sv_chop_by_type(StringView *sv, int (*f)(int));
// friend functions (they don't alter StringView arg(s)).
void sv_print_opt(StringView *s, char *prefix, char *suffix);
int sv_first_indexof(StringView *s, char c);
int sv_last_indexof(StringView *s, char c);
bool sv_hasprefix(StringView *s, StringView *prefix);
bool sv_hassuffix(StringView *s, StringView *suffix);
int sv_index_by_type(StringView *s, int (*f)(int));
#endif
#ifdef VJN_STRINGVIEW_IMPLEMENTATION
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
// friend functions
void sv_print_opt(StringView *s, char *prefix, char *suffix) {
    printf("%s"SV_Fmt"%s", prefix != 0 ? prefix : "", SV_Arg(*s),
            suffix != 0 ? suffix : "");
}
int sv_first_indexof(StringView *s, char c) {
    for (int i = 0; i < s->len; i++)
        if (s->data[i] == c) return i;
    return -1;
}
int sv_last_indexof(StringView *s, char c) {
    for (int i = s->len - 1; i >= 0; i--)
        if (s->data[i] == c) return i;
    return -1;
}
bool sv_hasprefix(StringView *s, StringView *prefix) {
    if (prefix->len > s->len) return false;
    if (prefix->len == s->len && prefix->data == s->data) return true;
    for (int i = 0; i < prefix->len; i++)
        if (prefix->data[i] != s->data[i]) return false;
    return true;
}
bool sv_hassuffix(StringView *s, StringView *suffix) {
    if (suffix->len > s->len) return false;
    if (suffix->len == s->len && suffix->data == s->data) return true;
    for (int i = suffix->len - 1; i >= 0; i--)
        if (suffix->data[i] != s->data[i]) return false;
    return true;
}
int sv_index_by_type(StringView *s, int (*f)(int)) {
    int index;
    for (index = 0; index < s->len && !f(s->data[index]); index++);
    return index == s->len ? -1 : index;
}
#endif
