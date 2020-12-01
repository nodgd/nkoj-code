#include <bits/stdc++.h>

using namespace std;

int main() {
    int N = 1, M = 0, L;
    scanf("%d", &L);
    for (int l = L; l >= 2; l >>= 1) {
        N ++, M += 2 + (l & 1);
    }
    printf("%d %d\n", N, M);
    for (int x = 1; L >= 2; L >>= 1, x ++) {
        printf("%d %d %d\n", x, x + 1, 0);
        printf("%d %d %d\n", x, x + 1, L >> 1);
        if (L & 1) printf("%d %d %d\n", x, N, L - 1);
    }
    return 0;
}