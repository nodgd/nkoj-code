#include <cstdio>

int A, B;

int trans(int a) {
    int b = 0;
    for (int i = 1; i * i <= a; i ++) {
        if (a % i == 0) {
            b += i;
            if (i != 1 && i * i != a) {
                b += a / i;
            }
        }
    }
    return b;
}

int main() {
    scanf("%d%d", &A, &B);
    int ans = 0;
    for (int a = A; a <= B; a ++) {
        int b = trans(a);
        if (b <= a) {
            continue;
        }
        int c = trans(b);
        if (c == a) {
            ans ++;
        }
    }
    printf("%d\n", ans);
    return 0;
}