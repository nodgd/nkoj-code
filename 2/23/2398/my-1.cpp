#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 30 + 5;
const int MAX_T = 200000 + 5;

int N, T;
struct Prob {
    int s, ds, c;
    bool operator < (const Prob &t) const {
        return c * t.ds < t.c * ds;
    }
} p[MAX_N];
int f[MAX_T];

int main() {
    scanf("%d%d", &N, &T);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d%d", &p[i].s, &p[i].ds, &p[i].c);
    }
    sort(p + 1, p + 1 + N);
    for (int i = 1; i <= N; i ++) {
        for (int t = T; t >= p[i].c; t --) {
            f[t] = max(f[t], f[t - p[i].c] + p[i].s - t * p[i].ds);
        }
    }
    for (int t = 1; t <= T; t ++) {
        f[t] = max(f[t], f[t - 1]);
    }
    printf("%d\n", f[T]);
    return 0;
}