#include <bits/stdc++.h>

using namespace std;

typedef long double f64;
const int MAX_N = 300000 + 5;
const int P = 998244353;
const int inv_2 = P + 1 >> 1;

int N;
int trs[MAX_N], trb[MAX_N];
int f[MAX_N];
f64 g[MAX_N];

void dp(int u) {
    int sc = 0, s1 = 0, s2 = 0;
    for (int v = trs[u]; v; v = trb[v]) {
        dp(v);
        if (!s1 || g[s1] < g[v]) s2 = s1, s1 = v;
        else if (!s2 || g[s2] < g[v]) s2 = v;
    }
    if (s1 && s2 && g[s1] < (g[s1] + g[s2]) * 0.5 + 1) {
        g[u] = (g[s1] + g[s2]) * 0.5 + 1;
        f[u] = (f[s1] + f[s2] + 2ll) * inv_2 % P;
    } else {
        g[u] = g[s1], f[u] = f[s1];
    }
}

int main() {
    scanf("%d", &N);
    for (int i = 2, fa; i <= N; i ++) {
        scanf("%d", &fa);
        trb[i] = trs[fa], trs[fa] = i;
    }
    dp(1);
    printf("%d\n", f[1]);
    return 0;
}