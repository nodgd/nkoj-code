#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 15 + 5;
const int MAX_M = 15 + 1000 + 5;

int N, M, a[MAX_M];
int op[MAX_M][3];
long long fac[MAX_N], f[MAX_N], ans;

int main() {
    while (scanf("%d%d", &N, &M) == 2) {
        for (int i = 1, x, y; i <= M; i ++) {
            static char u[10], v[10], w[10];
            scanf("%s%s%d%s%d", u, v, &x, w, &y);
            op[i][0] = u[1] == 'a' ? 1 : 2;
            op[i][1] = v[0] == 'a' ? x : x + N;
            op[i][2] = w[0] == 'a' ? y : y + N;
        }
        for (int i = fac[0] = 1; i <= N; i ++) {
            f[i] = 0, fac[i] = fac[i - 1] * i;
        }
        for (int s = 0; s < 1 << N; s ++) {
            int c = 0;
            for (int i = 0; i < N; i ++) {
                c += a[i + 1] = s >> i & 1;
            }
            for (int i = 1; i <= M; i ++) {
                int x = op[i][1], y = op[i][2];
                if (op[i][0] == 1) {
                    a[N + i] = max(a[x], a[y]);
                } else {
                    a[N + i] = min(a[x], a[y]);
                }
            }
            f[N - c + 1] += fac[c] * fac[N - c] * a[N + M];
        }
        ans = 0;
        for (int i = 1; i <= N; i ++) {
            ans += (f[i] - f[i + 1]) * i;
        }
        printf("%lld\n", ans);
    }
    return 0;
}