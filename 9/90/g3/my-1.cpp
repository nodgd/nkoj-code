#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 50 + 5;

int T, N, M;
int K[MAX_N];
int a[MAX_N][MAX_N << 1];
int p[MAX_N][MAX_N], q[MAX_N][MAX_N];
int l[MAX_N], r[MAX_N];

int main() {
    for (scanf("%d", &T); T --; ) {
        int res = [] () -> int {
            scanf("%d%d", &N, &M);
            for (int i = 1; i <= M; i ++) {
                scanf("%d", &K[i]);
                for (int j = 1; j <= K[i]; j ++) {
                    scanf("%d", &a[i][j]);
                    q[i][a[i][j]] = j;
                }
                for (int j = K[i]; j >= 1; j --) {
                    p[i][a[i][j]] = j;
                }
            }
            for (int i = 1; i <= M; i ++) {
                stack<int> s;
                for (int j = 1; j <= K[i]; j ++) {
                    int x = a[i][j];
                    if (s.empty() || s.top() != x) {
                        s.push(x);
                    } else {
                        s.pop();
                    }
                }
                if (!s.empty()) return 0;
            }
            for (int x = 1; x <= N; x ++) {
                int il, ir;
                for (il = 1; il <= M && !p[il][x]; il ++);
                if (il > M) continue;
                for (ir = M; ir >= 1 && !p[ir][x]; ir --);
                l[x] = il, r[x] = ir;
                for (int i = il; i <= ir; i ++) {
                    if (!p[i][x]) return 0;
                }
            }
            for (int i = 1; i < M; i ++) {
                for (int x = 1; x <= N; x ++) {
                    if (!p[i][x] || !p[i + 1][x]) continue;
                    for (int y = x + 1; y <= N; y ++) {
                        if (!p[i][y] || !p[i + 1][y]) continue;
                        int sp = p[i][x] - p[i][y];
                        int tp = p[i + 1][x] - p[i + 1][y];
                        if (sp * tp < 0) return 0;
                        int sq = q[i][x] - q[i][y];
                        int tq = q[i + 1][x] - q[i + 1][y];
                        if (sq * tq < 0) return 0;
                    }
                }
            }
            for (int i = 1; i <= M; i ++) {
                for (int x = 1; x <= N; x ++) {
                    if (p[i][x] + 1 < q[i][x]) {
                        for (int y = 1; y <= N; y ++) {
                            if (p[i][x] < p[i][y] && q[i][y] < q[i][x]) {
                                if (l[y] < l[x] || r[x] < r[y]) return 0;
                            }
                        }
                    }
                }
            }
            return 1;
        } ();
        printf(res ? "YES\n" : "NO\n");
        memset(K, 0, sizeof(K));
        memset(a, 0, sizeof(a));
        memset(p, 0, sizeof(p));
        memset(q, 0, sizeof(q));
        memset(l, 0, sizeof(l));
        memset(r, 0, sizeof(r));
    }
    return 0;
}