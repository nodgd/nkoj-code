#include <bits/stdc++.h>

using namespace std;

long long ff[30][30][30];

long long f(int a, int b, int c) {
    if (a < 0 || b < 0 || c < 0) return 1;
    if (ff[a][b][c]) return ff[a][b][c];
    if (a == b && a == c) return ff[a][b][c] = f(a - 1, b, c) + f(a, b - 1, c) + f(a, b, c - 1) + 1;
    if (a == b) return ff[a][b][c] = f(a - 1, b, c) + f(a, b - 1, c) + c + 1;
    if (a == c) return ff[a][b][c] = f(a - 1, b, c) + f(a, b, c - 1) + b + 2;
    if (b == c) return ff[a][b][c] = f(a, b - 1, c) + f(a, b, c - 1) + a + 3;
    return ff[a][b][c] = f(a, b - 1, c - 1) + f(a - 1, b, c - 1) + f(a - 1, b - 1, c) + 4;
}

int main() {
    int n, a, b, c;
    scanf("%d", &n);
    while (n --) {
        scanf("%d%d%d", &a, &b, &c);
        printf("%lld\n", f(a, b, c));
    }
    return 0;
}