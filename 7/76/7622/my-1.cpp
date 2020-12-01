#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 300000 + 5;

int N, A, B, a[MAX_N];

int main() {
    scanf("%d%d%d", &N, &A, &B);
    if (N < A + B - 1 || B < (N - 1) / A + 1) {
        printf("-1\n");
        return 0;
    }
    int x = N, m = 0;
    for (int k = 1; x > B; k ++) {
        int m = min(A, x - B + 1);
        for (int i = 1; i <= m; i ++) {
            a[(k - 1) * A + i] = x - m + i;
        }
        x -= m, B --;
    }
    for (; x; x --) {
        a[N - x + 1] = x;
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    return 0;
}