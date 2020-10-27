#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;

typedef long long i64;

int N, Q;
i64 c1[MAX_N][MAX_N], c2[MAX_N][MAX_N];
i64 a[MAX_N][MAX_N], ans;

int main() {
    scanf("%d%d", &N, &Q);
    while (Q --) {
        int r, c, l, s;
        scanf("%d%d%d%d", &r, &c, &l, &s);
        c1[r][c] += s;
        if (r + l <= N) {
            c1[r + l][c] -= s;
            if (c + 1 <= N) c2[r + l][c + 1] -= s;
            if (c + 1 + l <= N) c2[r + l][c + 1 + l] += s;
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            c1[i][j] += c1[i - 1][j];
            c2[i][j] += c2[i][j - 1];
            a[i][j] = a[i - 1][j - 1] + c1[i][j] + c2[i][j];
            ans ^= a[i][j];
        }
    }
    printf("%lld\n", ans);
    return 0;
}