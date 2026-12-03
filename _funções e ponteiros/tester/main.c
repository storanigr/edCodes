#include <stdio.h>

int main(void) {
    int a = 2, b, *p;
    *p = 3;
    b = a + (*p);
    printf("%d", b);
    return 0;
}