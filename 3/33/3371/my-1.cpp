#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_LEN = 1605;
const int BASE = 100000000;

int N, M, L0, L, Lx;
int ans[MAX_LEN], x[MAX_LEN];
char buf[20000];

int main() {
    scanf("%d%d", &N, &M);
    L0 = L = Lx = (M + 100) / 8;
    ans[L] = x[L] = 1;
    for (int k = 1; Lx > 0; k ++) {
        for (i64 i = 1, ov = 0; i <= Lx || ov; i ++) {
            ov += 1ll * x[i] * N;
            x[i] = ov % BASE;
            ov /= BASE;
        }
        for (; x[Lx + 1]; Lx ++);
        
        for (i64 i = Lx, ov = 0; i >= 1; i --) {
            ov = ov * BASE + x[i];
            x[i] = ov / k;
            ov %= k;
        }
        for (; Lx > 0 && !x[Lx]; Lx --);

        for (i64 i = 1, ov = 0; i <= Lx || ov; i ++) {
            ov += ans[i] + x[i];
            ans[i] = ov % BASE;
            ov /= BASE;
        }
        for (; ans[L + 1]; L ++);
    }
    int pos = sprintf(buf, "%d", ans[L]);
    for (int i = L - 1; i >= L0; i --) {
        pos += sprintf(buf + pos, "%08d", ans[i]);
    }
    pos += sprintf(buf + pos, ".");
    for (int i = L0 - 1; i >= 1; i --) {
        pos += sprintf(buf + pos, "%08d", ans[i]);
    }
    buf[M + 1] = 0;
    printf("%s\n",  buf);
    return 0;
}