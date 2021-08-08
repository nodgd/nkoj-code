#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}

typedef long long i64;
const int MAX_N = 100000 + 5;
const int MAX_M = 300000 + 5;
const int MAX_K = 200000 + 5;
const i64 INF64 = 1e18;

int N, M, K;
int elast[MAX_N];
struct Edge {
    int x, y, z, next;
} e[MAX_M];
int ver[MAX_N], pre[MAX_N];
i64 dis[MAX_N];

int root[MAX_N], total_node;
struct Node {
    int ls, rs, dis, e;
    i64 d;
} node[MAX_M + MAX_K * 40];

struct Pair {
    int root;
    i64 dis;
    bool operator < (const Pair &t) const {
        return dis + node[root].d < t.dis + node[t.root].d;
    }
};

int merge(int p, int q, int ty) {
    if (!p || !q) return p | q;
    if (node[p].d > node[q].d) swap(p, q);
    if (ty) node[++ total_node] = node[p], p = total_node;
    node[p].rs = merge(node[p].rs, q, ty);
    if (node[node[p].ls].dis < node[node[p].rs].dis) swap(node[p].ls, node[p].rs);
    node[p].dis = node[node[p].rs].dis + 1;
    return p;
}
void init_backward() {
    static int hn, h[MAX_N], ph[MAX_N];
    auto shift_up = [&] (int i) {
        int j = i >> 1, t = h[i];
        while (j >= 1) {
            if (dis[t] < dis[h[j]]) {
                ph[h[i] = h[j]] = i;
                i = j, j = i >> 1;
            } else break;
        }
        ph[h[i] = t] = i;
    };
    auto shift_down = [&] (int i) {
        int j = i << 1, t = h[i];
        while (j <= hn) {
            j += j < hn && dis[h[j]] > dis[h[j + 1]];
            if (dis[t] > dis[h[j]]) {
                ph[h[i] = h[j]] = i;
                i = j, j = i << 1;
            } else break;
        }
        ph[h[i] = t] = i;
    };
    for (int i = 1; i <= N; i ++) h[i] = ph[i] = i;
    for (int i = 1; i <= N; i ++) dis[i] = INF64;
    hn = N, dis[N] = 0, shift_up(N);
    for (int i = 1, u; i <= N; i ++) {
        ver[i] = u = h[1], h[1] = h[hn --];
        ph[u] = 0, ph[h[1]] = 1;
        shift_down(1);
        for (int j = elast[u], v; j; j = e[j].next) {
            if (dis[v = e[j].x] > dis[u] + e[j].z) {
                dis[v] = dis[u] + e[j].z, pre[v] = j;
                shift_up(ph[v]);
            }
        }
    }
}
void init_leftist() {
    for (int i = 1; i <= N; i ++) elast[i] = 0;
    for (int i = 1; i <= M; i ++) {
        e[i].next = elast[e[i].x];
        elast[e[i].x] = i;
    }
    total_node = M;
    for (int u = 1; u <= N; u ++) {
        root[u] = 0;
        for (int j = elast[u]; j; j = e[j].next) {
            if (j != pre[u]) {
                node[j].e = j;
                node[j].d = dis[e[j].y] + e[j].z - dis[u];
                node[j].dis = 1;
                root[u] = merge(root[u], j, 0);
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        int u = ver[i];
        root[u] = merge(root[u], root[e[pre[u]].y], 1);
    }
}

int main() {
    N = read_int(), M = read_int(), K = read_int();
    for (int i = 1; i <= M; i ++) {
        e[i].x = read_int(), e[i].y = read_int(), e[i].z = read_int();
        e[i].next = elast[e[i].y], elast[e[i].y] = i;
    }
    init_backward();
    init_leftist();
    static Pair h[MAX_K];
    int hn = 1;
    h[1].dis = dis[1];
    h[1].root = root[1];
    auto shift_up = [&] (int i) {
        int j = i >> 1;
        Pair t = h[i];
        while (j >= 1) {
            if (t < h[j]) {
                h[i] = h[j];
                i = j, j = i >> 1;
            } else break;
        }
        h[i] = t;
    };
    auto shift_down = [&] (int i) {
        int j = i << 1;
        Pair t = h[i];
        while (j <= hn) {
            j += j < hn && h[j + 1] < h[j];
            if (h[j] < t) {
                h[i] = h[j];
                i = j, j = i << 1;
            } else break;
        }
        h[i] = t;
    };
    printf("%lld\n", dis[1] == INF64 ? -1 : dis[1]);
    for (int k = 2; k <= K; k ++) {
        if (!hn) { printf("-1\n"); continue; }
        Pair t = h[1], tt;
        printf("%lld\n", t.dis + node[t.root].d);
        h[1] = h[hn --];
        shift_down(1);
        if (node[t.root].ls) {
            tt.root = merge(node[t.root].ls, node[t.root].rs, 1);
            tt.dis = t.dis;
            h[++ hn] = tt;
            shift_up(hn);
        }
        if (tt.root = root[e[node[t.root].e].y]) {
            tt.dis = t.dis + node[t.root].d;
            h[++ hn] = tt;
            shift_up(hn);
        }
    }
    return 0;    
}