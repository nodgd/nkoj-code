#include <stdio.h>

using namespace std;

int main() {
    int y, x, s, n = 0;
    scanf("%d%d%d", &y, &x, &s);
    while (s >= y) {
        s -= y;
        n ++;
        y -= y > x;
    }
    printf("%d\n", n);
    return 0;
}