#include <bits/stdc++.h>

using namespace std;

const int MAX_M = 5000 + 5;

int N, M;
int f[MAX_M], q[MAX_M], qf[MAX_M], qh, qt;

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        int v, w, c;
        scanf("%d%d%d", &v, &w, &c);
        c = min(c, M / v);
        if (c <= 8) {
            for (int j = M; j >= v; j --) {
                for (int k = 0; k <= c && k * v <= j; k ++) {
                    f[j] = max(f[j], f[j - k * v] + k * w);
                }
            }
        } else {
            int n = M / v;
            for (int j0 = 0; j0 < v; j0 ++) {
                n -= j0 + n * v > M;
                qh = 0, qt = -1;
                for (int k = 0, j = j0; k <= n; k ++, j += v) {
                    int tmp = f[j] - k * w;
                    for (; qh <= qt && qf[qt] <= tmp; qt --);
                    q[++ qt] = k, qf[qt] = tmp;
                    qh += k - q[qh] > c;
                    f[j] = qf[qh] + k * w;
                }
            }
        }
    }
    printf("%d\n", f[M]);
    return 0;
}