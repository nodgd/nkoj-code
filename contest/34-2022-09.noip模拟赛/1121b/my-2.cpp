#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 2000 + 5;
const int MAX_V = 4000 + 5;
const int MAX_E = 12000 + 5;
const int INF32 = 1e9;

int N, V;
int al[MAX_N], ar[MAX_N], av[MAX_V], ac[MAX_V], as[MAX_V], af[MAX_V];
int dis[MAX_V], inq[MAX_V], cnt[MAX_V], q[MAX_V], qh, qt;
int E, elast[MAX_E], ey[MAX_E], ez[MAX_E], enext[MAX_E];

void add_edge(int x, int y, int z) {
    E ++, ey[E] = y, ez[E] = z, enext[E] = elast[x], elast[x] = E;
}
bool check(int K) {
    E = 0;
    for (int i = 1; i <= V; i ++) {
        elast[i] = inq[i] = cnt[i] = 0, dis[i] = INF32;
    }
    for (int i = 2; i <= V; i ++) {
        add_edge(i - 1, i, ac[i - 1] ? av[i] - av[i - 1] : 0);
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
    return true;
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d", &al[i], &ar[i]);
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
    printf("%d\n", l);
    vector<int> p;
    for (int i = 2; i <= V; i ++) {
        for (int j = 0, c = dis[i] - dis[i - 1]; j < c; j ++) {
            p.push_back(av[i - 1] + j);
        }
    }
    // printf("p.size=%d\n", (int)p.size());
    // for (int j = 0; j < (int)p.size(); j ++) {
    //     printf("%d%c", p[j], j + 1 < (int)p.size() ? ' ' : '\n');
    // }
    for (int i = 2, j = 0; i <= V; i ++) {
        for (as[i] = as[i - 1]; j < (int)p.size() && p[j] < av[i]; j ++) {
            as[i] ++;
        }
        // printf("i=%d, av=%d, as=%d\n", i, av[i], as[i]);
    }
    for (int i = 1; i <= N; i ++) {
        af[i] = as[ar[i]] - as[al[i]];
    }
    for (; p.size(); p.pop_back()) {
        int x = p.back(), ok = 1;
        for (int i = 1; i <= N && ok; i ++) {
            if (av[al[i]] <= x && x < av[ar[i]]) {
                if (!-- af[i]) ok = 0;
            }
        }
        if (!ok) break;
    }
    // printf("%d\n", (int)p.size());
    for (int j = 0; j < (int)p.size(); j ++) {
        printf("%d%c", p[j], j + 1 < (int)p.size() ? ' ' : '\n');
    }
    return 0;
}