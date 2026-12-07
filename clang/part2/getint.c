/* Mon Dec  7 06:47:07 AM IST 2026 */
/* By: Tia Nammour */
#include <stdio.h>
#include <ctype.h>
#define SIZE 5
int main(int argc, char *argv[])
{
    int n, array[SIZE], getint(int*), ret;;
    for (n = 0; n < SIZE && (ret = getint(array+n)) != EOF; n++)
        printf("ret: %d, %d\n", ret, array[n]);
}

// const size_t N = 256;
#define N 256
static char buffer[N];
static char *bufp = buffer;
int getch(void) {
    return bufp > buffer ? *--bufp : getchar();
}
void ungetch(int c) {
    if (bufp < buffer + N) *bufp++ = c;
    else fprintf(stderr,"Buffer overflow\n");
}
// returns EOF for end of file, zero if the next input is not a number,
// and a positive value if the input contains a valid number.
int getint(int *pn) {
    int c, sign;
    while(isspace(c = getch()));
    if (!isdigit(c) && c != EOF && c != '-' && c != '+') {
        ungetch(c);
        return 0;
    }
    sign = c == '-' ? -1 : 1;
    if (c == '+' || c == '-') {
        c = getch();
        if (!isdigit(c) && c != EOF) {
            ungetch(c);
            return 0;
        }
    }
    do {
        *pn = 10 * *pn + (c - '0');
    } while (isdigit(c = getch()));
    // for (*pn = 0; isdigit(c); c = getch())
    //     *pn = 10 * *pn + (c - '0');
    *pn *= sign;
    if (c != EOF) ungetch(c);
    return c;
}
int getint2(int *pn) {
    *pn = 0;
    int c, sign = 1;
    while (isspace(c = getch()));
    if (c == '-' || c == '+') {
        if (c == '-') sign = -1;
    } else ungetch(c);
    while ((c = getch()) != '\n' && c != EOF) {
        printf("c = %d\n", c);
        if (!isdigit(c)) return 0;
        *pn *= 10;
        *pn += c - '0';
    }
    *pn *= sign;
    return c == EOF ? c : 1;
}
