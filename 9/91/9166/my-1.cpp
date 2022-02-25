#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 1000 + 5;
const int INF32 = 1e9;

int N, K, M;
i64 a[MAX_N];

void dp(int k, int fl, int fr, vector<i64> &f) {
    f.resize(fr - fl + 1);
    if (k == 1) {
        for (int i = fl; i <= fr; i ++) {
            f[i - fl] = 1 <= i && i <= N ? a[i] : -INF32;
        }
    } else if (k & 1) {
        vector<i64> g;
        int gl = max(fl - N, k - 1), gr = min(fr - 1, (k - 1) * N);
        dp(k - 1, gl, gr, g);
        for (int i = fl; i <= fr; i ++) {
            i64 t = -INF32;
            int jl = max(1, i - gr), jr = min(N, i - gl);
            for (int j = jl; j <= jr; j ++) {
                t = max(t, a[j] + g[i - j - gl]);
            }
            f[i - fl] = t;
        }
    } else {
        vector<i64> g;
        int gl = (fl >> 1) - (N >> 1), gr = (fr + 1 >> 1) + (N + 1 >> 1);
        gl = max(gl, k >> 1);
        gr = min(gr, (k >> 1) * N);
        dp(k >> 1, gl, gr, g);
        for (int i = fl; i <= fr; i ++) {
            i64 t = -INF32;
            int jl = max(gl, i - gr), jr = min(gr, i - gl);
            for (int j = jl; j <= jr; j ++) {
                t = max(t, g[j - gl] + g[i - j - gl]);
            }
            f[i - fl] = t;
        }
    }
}
int main() {
    scanf("%d%d%d", &N, &K, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    vector<i64> f;
    dp(K, M, M, f);
    printf("%lld\n", f[0]);
    return 0;
}