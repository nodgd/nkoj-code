#include <bits/stdc++.h>

using namespace std;

int ans = 1e9, f[305][30005];

void dfs(int t, int d, int r) {
    if (t == 1 || d == 0) { ans = min(ans, r + d * d); return; }
    if (t == 0 || r >= ans) return;
    if (t > d) t = d;
    if (t <= 300 && f[t][d] && f[t][d] < r) return;
    if (t <= 300 && !f[t][d]) f[t][d] = r;
    double w = t * (t + 1.0) * (t * 2 + 1) / 6;
    if (r + ceil(d * d / w) >= ans) return;
    int s = ceil(d / w);
    dfs(t - 1, d - s * t, r + s * s);
    s --;
    dfs(t - 1, d - s * t, r + s * s);
}

int main() {
    int T, D;
    scanf("%d%d", &T, &D);
    dfs(T, D, 0);
    printf("%d\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}