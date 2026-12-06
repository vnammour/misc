/* Sat Dec  5 02:37:18 PM IST 2026 */
/* By: vnammour */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
typedef struct {
    const char *data;
    // size_t len;
    unsigned int len;
} StringView;

StringView init(const char *str) {
    return (StringView){
        .data = str,
        .len = str != 0 ? strlen(str): 0,
    };
}
#define SV_FMT "%.*s"
#define SV_Arg(s)   (s).len,(s).data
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
    while (sv->len > 0 && isspace(sv->data[0])) sv->data++, sv->len--;
    // or
    // while (sv->len > 0 && isspace(sv->data[0]))
    //     sv_chop_left(sv,1);
}
void sv_trim_right(StringView *sv) {
    while (sv->len > 0 && isspace(sv->data[sv->len-1])) sv->len--;
}
void sv_trim(StringView *sv) {
    sv_trim_left(sv);
    sv_trim_right(sv);
}
StringView sv_chop_by_delim(StringView *sv, char delim) {
    size_t len = sv->len;
    const char *p = sv->data;
    while (sv->len > 0 && sv->data[0] != delim) sv->data++,sv->len--;
    len -= sv->len;
    if (sv->len > 0 && sv->data[0] == delim) sv->data++, sv->len--;
    return (StringView) {.data = p, .len = len};
}

StringView sv_chop_by_type(StringView *sv, int (*f)(int)) {
    size_t len = sv->len;
    const char *p = sv->data;
    while (sv->len > 0 && !f(sv->data[0])) sv->data++, sv->len--;
    len -= sv->len;
    if (sv->len > 0 && f(sv->data[0])) sv->data++, sv->len--;
    return (StringView) {.data = p, .len = len};
}

int sv_compare(StringView *sv1, StringView *sv2) {
    size_t len = sv1->len < sv2->len ? sv1->len : sv2->len;
    for (size_t i = 0; i < len; i++)
        if (sv1->data[i] != sv2->data[i])
            return sv1->data[i] - sv2->data[i];
    return sv1->len - sv2->len;
}
int main(int argc, char *argv[])
{
    FILE *fp = fopen(__FILE__,"rb");
    if (fp == NULL) {printf("FILE NOT FOUND\n"); return 0;}
    // fseek, ftell
    size_t capacity = 1024 * 1024;
    char *buffer = malloc(capacity);
    size_t size = fread(buffer,1,capacity,fp);
    buffer[size < capacity ? size : size -1] = '\0';
    StringView s = {.len = size, .data = buffer};
    size_t line_count = 0;
    while (s.len > 0) {
        // StringView line = sv_chop_by_delim(&s, '\n');
        StringView line = sv_chop_by_type(&s, isspace);
        ++line_count;
        if (line.len > 0) printf("|"SV_FMT"|\n", SV_Arg(line));
    }
    printf("line_count = %ld\n", line_count);
}
void test1() {
    const char *str = "        hello, world!         ";
    printf("%p\n", str);
    StringView sv = init(str);
    sv_trim(&sv);
    printf("%.*s\n", sv.len,sv.data);
    sv_chop_left(&sv,2);
    printf("%.*s\n", sv.len,sv.data);
    sv_chop_right(&sv,3);
    printf("%.*s\n", sv.len,sv.data);
    StringView t = sv_chop_by_delim(&sv,',');
    printf("%.*s\n", t.len, t.data);
    printf("%.*s\n", sv.len, sv.data);
}
void test2() {
    const char *str = "         hello, world, hey        ";
    StringView sv = init(str);
    sv_trim(&sv);
    StringView t = sv_chop_by_delim(&sv,',');
    printf(SV_FMT"\n", SV_Arg(t));
    printf(SV_FMT"\n", SV_Arg(sv));
    printf("|"SV_FMT"|"SV_FMT"|\n",SV_Arg(t),SV_Arg(sv));
}
#define N 256
void test3() {
    FILE *fp = fopen(__FILE__,"r");
    char buf[N];
    StringView temp;
    while (fgets(buf,N,fp) != 0) {
        // printf("%s", buf);
        StringView sv = init(buf);
        while ((temp = sv_chop_by_delim(&sv,';')).len > 0)
            printf(SV_FMT, SV_Arg(temp));
    }
    fclose(fp);
}
int getLine(char *s, int lim) {
    return 0;
}
