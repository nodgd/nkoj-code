#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int T, N;
char a[MAX_N];
int f[MAX_N], g[MAX_N];
int s[MAX_N], s_top;
long long ans;

int main() {
    for (scanf("%d", &T); T --; ) {
        scanf("%d", &N);
        scanf("%s", a + 1);
        f[0] = 0;
        for (int i = 1; i <= N; i ++) {
            f[i] = f[i - 1] + (a[i] == '(' ? 1 : -1);
            g[i] = f[i] * 2 - i;
        }
        ans = 0;
        for (int l = 0; l < N; l ++) {
            int p = l;
            for (int r = l + 1; r <= N; r ++) {
                if (g[p] > g[r]) p = r;
                int t = abs(f[r] - f[l]) + (p == l ? 0 : r - p);
                printf("l+1=%d, r=%d, p=%d, t=%d\n", l + 1, r, p, t);
                ans += t;
            }
        }
        printf("%lld\n", ans);
    }
    return 0;
}