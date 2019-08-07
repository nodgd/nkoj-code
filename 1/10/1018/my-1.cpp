#include <cstdio>

int main() {
    int a = 0;
    int b = 0;
    for (int i = 1; i <= 12; i ++) {
        a += 300;
        int c;
        scanf("%d", &c);
        a -= c;
        if (a < 0) {
            printf("%d\n", - i);
            break;
        }
        b += a - a % 100;
        a %= 100;
    }
    if (a >= 0) {
        printf("%d\n", (int) (a + b * 1.2));
    }
    return 0;
}