#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 5000 + 5;

int N;
struct Node {
    int l, r;
} a[MAX_N];
int b[MAX_N << 1], lnk[MAX_N], prx[MAX_N], pry[MAX_N];
int ans, q[MAX_N], qh, qt;
bitset<MAX_N> edge[MAX_N], vis, tmp;

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d", &a[i].l, &a[i].r);
        b[a[i].r] = 1;
    }
    sort(a + 1, a + 1 + N, [] (const Node &a, const Node &b) {
        return a.l < b.l;
    });
    for (int i = 1, x[2] = {}; i <= N << 1; i ++) {
        b[i] = ++ x[b[i]];
    }
    for (int i = 1; i <= N; i ++) {
        edge[b[a[i].r]].set(N + 1);
        for (int j = i + 1; j <= N; j ++) {
            if (a[i].r < a[j].l) break;
            if (a[i].r < a[j].r) {
                edge[b[a[i].r]].set(b[a[j].l]);
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        [=] () {
            q[qh = 0] = i, qt = 1, prx[i] = 0;
            vis.set();
            while (qh != qt) {
                int u = q[qh ++];
                auto tmp = edge[u] & vis;
                for (int v = tmp._Find_first(); v <= N; v = tmp._Find_next(v)) {
                    vis.reset(v);
                    if (!lnk[v]) {
                        ans ++, lnk[v] = u;
                        for (int x = u; x != i; x = prx[x]) lnk[pry[x]] = prx[x];
                        return;
                    } else {
                        prx[lnk[v]] = u, pry[lnk[v]] = v;
                        q[qt ++] = lnk[v];
                    }
                }
            }
        } ();
    }
    printf("%d\n", N * 2 - ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}