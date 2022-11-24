// https://codeforces.com/gym/103934/problem/A
// 格式略有不同

#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 2500 + 5;
const int MAX_V = 5000 + 5;
const int MAX_E = 15000 + 5;
const int INF32 = 1e9;

int N, V;
i64 al[MAX_N], ar[MAX_N], av[MAX_V], ac[MAX_V];
int dis[MAX_V], inq[MAX_V], cnt[MAX_V], q[MAX_V], qh, qt;
int E, elast[MAX_E], ey[MAX_E], ez[MAX_E], enext[MAX_E];

void add_edge(int x, int y, int z) {
    // printf("edge: %d -> %d  %d\n", x, y, z);
    E ++, ey[E] = y, ez[E] = z, enext[E] = elast[x], elast[x] = E;
}
bool check(int K) {
    E = 0;
    for (int i = 1; i <= V; i ++) {
        elast[i] = inq[i] = cnt[i] = 0, dis[i] = INF32;
    }
    for (int i = 2; i <= V; i ++) {
        add_edge(i - 1, i, ac[i - 1] ? 1 : 0);
        add_edge(i, i - 1, 0);
    }
    for (int i = 1; i <= N; i ++) {
        add_edge(al[i], ar[i], K);
        add_edge(ar[i], al[i], -1);
    }
    dis[1] = 0, inq[1] = cnt[1] = 1;
    q[qh = 0] = 1, qt = 1;
    while (qh != qt) {
        int u = q[qh ++];
        if (qh == MAX_V) qh = 0;
        inq[u] = 0;
        for (int j = elast[u], v; j; j = enext[j]) {
            if (dis[v = ey[j]] > dis[u] + ez[j]) {
                dis[v] = dis[u] + ez[j];
                if (!inq[v]) {
                    if (++ cnt[v] == V) return false;
                    inq[v] = 1, q[qt ++] = v;
                    if (qt == MAX_V) qt = 0;
                }
            }
        }
    }
    // for (int i = 1; i <= V; i ++) {
    //     printf("i=%d,av=%d,ac=%d,dis=%d,cnt=%d\n", i, av[i], ac[i], dis[i], cnt[i]);
    //     for (int j = elast[i]; j; j = enext[j]) {
    //         if (dis[ey[j]] > dis[i] + ez[j]) {
    //             printf("    ey=%d,ez=%d, dis=%d\n", ey[j], ez[j], dis[ey[j]]);
    //         }
    //     }
    // }
    return true;
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%lld%lld", &al[i], &ar[i]);
        av[++ V] = al[i];
        av[++ V] = ++ ar[i];
    }
    sort(av + 1, av + 1 + V);
    V = unique(av + 1, av + 1 + V) - av - 1;
    for (int i = 1; i <= N; i ++) {
        al[i] = lower_bound(av + 1, av + 1 + V, al[i]) - av;
        ar[i] = lower_bound(av + 1, av + 1 + V, ar[i]) - av;
        ac[al[i]] ++, ac[ar[i]] --;
    }
    for (int i = 1; i <= V; i ++) {
        ac[i] += ac[i - 1];
    }
    // check(2);
    // return 0;
    int l = 1, r = N;
    while (l < r) {
        int mid = l + r >> 1;
        if (check(mid)) {
            r = mid;
        } else {
            l = mid + 1;
        }
    }
    check(l);
    // printf("l=%d\n", l);
    printf("%d\n", dis[V]);
    for (int i = 2; i <= V; i ++) {
        if (dis[i - 1] < dis[i]) {
            printf("%lld%c", av[i - 1], dis[i] < dis[V] ? ' ' : '\n');
        }
    }
    return 0;
}