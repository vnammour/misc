/* Thu Dec 17 11:39:10 AM IST 2026 */
/* By: Tia Nammour */
#ifndef VJN_STRING_H
#define VJN_STRING_H
#include <stddef.h>
size_t vjn_strlen(const char *str);
char *vjn_strcpy(char *dst, const char *src);
char *vjn_strcat(char *dst, const char *src);
int vjn_strcmp(const char *s, const char *t);
int vjn_strncmp(const char *s, const char *t, size_t n);
char *vjn_strncat(char *dst, const char *src, size_t n);
int vjn_strend(const char *s, const char *t);
char *vjn_strstr(const char *haystack, const char *needle);
#endif
#ifdef VJN_STRING_IMPLEMENTATION
size_t vjn_strlen(const char *str) {
    const char *p = str;
    while (*p++);
    return --p - str;
}
char *vjn_strcpy(char *dst, const char *src) {
    char *p = dst; const char *s = src;
    while ((*p++ = *s++));
    return dst;
}
// copies src to end of dst
char *vjn_strcat(char *dst, const char *src) {
    char *p = dst + vjn_strlen(dst);
    const char *s = src;
    while ((*p++ = *s++));
    return dst;
}
int vjn_strcmp(const char *s, const char *t) {
    for (; *s == *t; s++,t++)
        if (*s == '\0') return 0;
    return *s - *t;
}
int vjn_strncmp(const char *s, const char *t, size_t n) {
    for (const char *p = s + n - 1; s < p && *s == *t; s++, t++)
        if (*s == '\0' || *t == '\0') return 0;
    return *s - *t;
}
char *vjn_strncat(char *dst, const char *src, size_t n) {
    char *p = dst + vjn_strlen(dst);
    const char *s = src;
    while (s < src + n && (*p++ = *s++));
    return dst;
}
// returns 1 if t occurs at end of s, 0 otherwise
int vjn_strend(const char *s, const char *t) {
    size_t slen = vjn_strlen(s), tlen = vjn_strlen(t);
    if (tlen > slen) return 0;
    return !vjn_strcmp(s+slen-tlen,t);
}
// finds the 1st occurrence of the substring t in s.
char *vjn_strstr(const char *s, const char *t) {
    const char *p = s;
    size_t tlen;
    if (t == NULL || (tlen = vjn_strlen(t)) == 0)
        return (char*) p;
    int slen = s == NULL ? 0 : vjn_strlen(s);
    if (tlen > slen) return NULL;
    const char *q = s + slen - tlen;
    while (p <= q) {
        if (*p == *t && p[tlen-1] == t[tlen-1]) {
            // printf("%s\n", p);
            if (vjn_strncmp(p,t,tlen) == 0) return (char*) p;
            else p += tlen;
        } else ++p;
    }
    return NULL;
}
#endif
