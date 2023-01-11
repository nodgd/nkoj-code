#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 15 + 5;
const int MAX_M = 105 + 5;
const int MAX_2N = 1 << 15 | 5;
const int P = 1000000007;

int N, M;
int e[MAX_N], pw[MAX_M], pc[MAX_2N], f[MAX_2N];

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1, x, y; i <= M; i ++) {
        scanf("%d%d", &x, &y);
        e[x - 1] |= 1 << y - 1;
    }
    for (int i = 1; i < 1 << N; i ++) {
        pc[i] = pc[i >> 1] + (i & 1);
    }
    for (int i = pw[0] = 1; i <= M; i ++) {
        pw[i] = pw[i - 1] << 1, pw[i] -= pw[i] >= P ? P : 0;
    }
    for (int s = 1; s < 1 << N; s ++) {
        if ((s & 1) != (s >> 1 & 1)) continue;
        f[s] = 1;
        for (int t = s - 1 & s; t; t = t - 1 & s) {
            if ((t & 1) != (t >> 1 & 1)) continue;
            int tmp = f[t], cnt = 0;
            for (int x = 0; x < N; x ++) {
                if (t >> x & 1) {
                    tmp = 1ll * tmp * (pw[pc[e[x] & s - t]] - 1) % P;
                } else if (s >> x & 1) {
                    cnt += pc[e[x] & t];
                }
            }
            f[s] = (f[s] + 1ll * tmp * pw[cnt]) % P;
        }
    }
    int ans = pw[M] - f[(1 << N) - 1];
    ans += ans < 0 ? P : 0;
    printf("%d\n", ans);
    return 0;    
}