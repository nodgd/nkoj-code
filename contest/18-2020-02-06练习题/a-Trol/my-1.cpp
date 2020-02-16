#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

typedef unsigned long long u64;

void solve(u64 n, u64 cnt[]) {
    static u64 f[20][200][2];
    static char n_[20];
    sprintf(n_ + 1, "%lld", n);
    int len = strlen(n_ + 1);
    memset(f, 0, sizeof(f));
    f[0][0][0] = 1;
    for (int i = 0; i < len; i ++) {
        int ni = n_[i + 1] - '0';
        for (int s = 0; s <= 9 * i; s ++) {
            if (f[i][s][0]) {
                for (int x = 0; x <= ni; x ++) {
                    f[i + 1][s + x][x < ni] += f[i][s][0];
                }
            }
            if (f[i][s][1]) {
                for (int x = 0; x <= 9; x ++) {
                    f[i + 1][s + x][1] += f[i][s][1];
                }
            }
        }
    }
    for (int s = 0; s <= 9 * len; s ++) {
        cnt[s] = f[len][s][0] + f[len][s][1];
    }
}

int main() {
    static int f[200];
    for (int i = 0; i < 200; i ++) {
        int s = 0;
        for (int x = i; x; s += x % 10, x /= 10);
        f[i] = i == s ? s : f[s];
    }
    int Q;
    scanf("%d", &Q);
    while (Q --) {
        u64 l, r, ans = 0;
        static u64 cnt_l[200], cnt_r[200];
        scanf("%lld%lld", &l, &r);
        solve(l - 1, cnt_l);
        solve(r, cnt_r);
        for (int i = 0; i < 200; i ++) {
            ans += (cnt_r[i] - cnt_l[i]) * f[i];
        }
        printf("%lld\n", ans);
        memset(cnt_l, 0, sizeof(cnt_l));
        memset(cnt_r, 0, sizeof(cnt_r));
    }
    return 0;
}