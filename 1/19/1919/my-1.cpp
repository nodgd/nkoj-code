#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 50000 + 5;

int N, L;
i64 s[MAX_N], a[MAX_N], b[MAX_N], d[MAX_N], f[MAX_N];
int n, c[MAX_N];

int check_slope(int i, int j, i64 k) {
    i64 t = (b[j] - b[i]) * k - (d[j] - d[i]);
    return t > 0 ? 1 : t < 0 ? -1 : 0;
}
int cross(int i, int j, int k) {
    i64 t = (b[j] - b[i]) * (d[k] - d[i]) - (b[k] - b[i]) * (d[j] - d[i]);
    return t > 0 ? 1 : t < 0 ? -1 : 0;
}

int main() {
    scanf("%d%d", &N, &L);
    for (int i = 1, ci; i <= N; i ++) {
        scanf("%d", &ci);
        s[i] = s[i - 1] + ci;
        a[i] = s[i] + i - 1 - L;
        b[i] = s[i] + i;
    }
    f[0] = 0;
    d[0] = 0;
    c[n = 1] = 0;
    for (int i = 1, jj = 1; i <= N; i ++) {
        for (; jj < n && check_slope(c[jj], c[jj + 1], a[i] << 1) > 0; jj ++);
        int j = c[jj];
        f[i] = f[j] + (a[i] - b[j]) * (a[i] - b[j]);
        d[i] = f[i] + b[i] * b[i];
        for (; jj < n && cross(c[n - 1], c[n], i) <= 0; n --);
        c[++ n] = i;
    }
    printf("%lld\n", f[N]);
    return 0;
}