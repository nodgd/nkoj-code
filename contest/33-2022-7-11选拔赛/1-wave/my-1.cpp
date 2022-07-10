#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 2000 + 5;
const int P = 1000000007;

int N, K, M, A;
int a[MAX_N], c[MAX_N], b[MAX_N], ar[MAX_N];
int F, f[MAX_N][MAX_N], ans;

int query(int g[], int l, int r) {
    long long t = 0;
    for (int i = r; i >= 1; i -= i & -i) {
        t += g[i];
    }
    for (int i = l - 1; i >= 1; i -= i & -i) {
        t -= g[i];
    }
    t %= P, t += t < 0 ? P : 0;
    return t;
}
void modify(int g[], int p, int v) {
    for (int i = p; i <= A; i += i & -i) {
        g[i] += v, g[i] -= g[i] >= P ? P : 0;
    }
}

int main() {
    scanf("%d%d", &N, &K);
    M = 1;
    for (int i = 1; i <= K; i ++) {
        scanf("%d", &c[i]);
        for (int j = 1; j <= c[i]; j ++) {
            b[M + j] = i & 1 ? 1 : -1;
        }
        M += c[i];
    }
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
        ar[i] = a[i];
    }
    sort(ar + 1, ar + 1 + N);
    A = unique(ar + 1, ar + 1 + N) - ar - 1;
    for (int i = 1; i <= N; i ++) {
        a[i] = lower_bound(ar + 1, ar + 1 + A, a[i]) - ar;
    }
    F = 1;
    for (int i = 1; i <= N; i ++) {
        for (int j = min(F + 1, M), t; j >= 2; j --) {
            if (b[j] == 1) {
                t = query(f[j - 1], 1, a[i]);
            } else {
                t = query(f[j - 1], a[i], A);
            }
            modify(f[j], a[i], t);
            if (t && F < j) F = j;
        }
        modify(f[1], a[i], 1);
    }
    ans = query(f[M], 1, A);
    printf("%d\n", ans);
    return 0;
}