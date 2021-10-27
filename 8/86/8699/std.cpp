#include <bits/stdc++.h>
using namespace std;
const int N = 5e6 + 5;

int n, w;

struct SparseTable {
    int suf_max[N];
    int f[2][N], len, t;
    void init() { t = 0; len = 1; }
    void nextRound() {
        if(len+len > n) return;
        t ^= 1;
        for(int i = 1; i <= n-len*2+1; i++) {
            f[t][i] = max(f[!t][i], f[!t][i+len]);
        }
        len <<= 1;
    }
    int query(int l, int r) {
        return max(f[t][l], f[t][r-len+1]);
    }
}ST;

int main() {
    scanf("%d%d", &n, &w);
    ST.init();
    int *a = ST.f[ST.t], *b = ST.suf_max;
    for(int i = 1; i <= n; ++i) {
        scanf("%d", &a[i]);
    }
    for(int i = n; i > 0; --i) {
        b[i] = max(b[i+1], a[i]);
    }
    int ans = n;
    for(int i = 1; i <= n; ++i) {
        if(i > ST.len*2) ST.nextRound();
        long long cur = -1;
        for(int j = 1; j <= n; j += i) {
            if(j + i - 1 <= n) {
                cur += ST.query(j, min(j+i-1, n)) + 1;
            }else {
                cur += b[j] + 1;
            }
            if(cur > w) break;
        }
        if(cur <= w) {
            ans = i;
            break;
        }
    }
    printf("%d\n", ans);
    return 0;
}
