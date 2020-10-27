#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 40 + 5;
const int MAX_2N = 1 << 20 | 5;

int N, N0, np, nq;
int a[MAX_N], ar[MAX_N], b[MAX_N];
i64 M, ans;
struct Pair {
    int ma;
    i64 sb;
    bool operator < (const Pair &t) const {
        return sb < t.sb;
    }
} p[MAX_2N], q[MAX_2N];

void dfs1(int i, int ma, i64 sb) {
    if (i > N0) {
        p[++ np] = (Pair) {ma, sb};
        return;
    }
    dfs1(i + 1, ma, sb);
    if (ma <= a[i]) {
        dfs1(i + 1, a[i], sb + b[i]);
    }
}
void dfs2(int i, int ma, i64 sb) {
    if (i == N0) {
        q[++ nq] = (Pair) {ma, sb};
        return;
    }
    dfs2(i - 1, ma, sb);
    if (a[i] <= ma) {
        dfs2(i - 1, a[i], sb + b[i]);
    }
}

int main() {
    scanf("%d%lld", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d", &a[i], &b[i]);
        ar[i] = a[i];
    }
    sort(ar + 1, ar + 1 + N);
    N0 = unique(ar + 1, ar + 1 + N) - ar - 1;
    for (int i = 1; i <= N; i ++) {
        a[i] = lower_bound(ar + 1, ar + 1 + N0, a[i]) - ar;
    }
    N0 = N >> 1;
    dfs1(1, 1, 0);
    dfs2(N, N, 0);
    sort(p + 1, p + 1 + np);
    sort(q + 1, q + 1 + nq);
    for (int i = 1; i <= N; i ++) {
        ar[i] = 0;
    }
    for (int i = 1, j = nq; i <= np; i ++) {
        for (; j && p[i].sb + q[j].sb >= M; j --) {
            for (int k = q[j].ma; k >= 1; k -= k & -k) {
                ar[k] ++;
            }
        }
        for (int k = p[i].ma; k <= N; k += k & -k) {
            ans += ar[k];
        }
    }
    printf("%lld\n", ans);
    return 0;
}