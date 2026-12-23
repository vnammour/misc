/* Thu Dec 17 12:12:35 PM IST 2026 */
/* By: Tia Nammour */
#ifndef IOUTILS_H
#define IOUTILS_H
#include <stdio.h>
#define BUFSIZE 256
static int buf[BUFSIZE];
static int *bufp = buf;
static inline int getch(void) {
    return bufp > buf ? *--bufp : getchar();
}
static inline void ungetch(int c) {
    if (bufp < buf + BUFSIZE) *bufp++ = c;
}
int getLine(char *line, size_t lim);
#endif
#ifdef VJN_IOUTILS_IMPLEMENTATION
int getLine(char *line, size_t lim) {
    char *p = line;
    while (--lim > 0 && (*p++ = getch()) != EOF && p[-1] != '\n');
    if (p[-1] == EOF) --p;
    *p = '\0';
    return p - line;
}
#endif
