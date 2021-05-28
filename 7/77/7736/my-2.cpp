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

const int MAX_N = 200000 + 5;
const int MAX_SEG = 8000000 + 5;

int N, M, Q;
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int dep[MAX_N], lg2[MAX_N], E, ev[20][MAX_N << 1], ep[MAX_N];
int av[20][MAX_N], al[MAX_N], alrt[MAX_N];
int aprt[MAX_N], tot;
vector<int> ap[MAX_N];
struct SegmentNode {
    int ls, rs, cnt;
} node[MAX_SEG];

void segment_modify(int &i, int l, int r, int pos) {
    node[++ tot] = node[i], node[i = tot].cnt ++;
    if (l == r) return;
    pos <= l + r >> 1 ? 
    segment_modify(node[i].ls, l, l + r >> 1, pos) :
    segment_modify(node[i].rs, l + r + 2 >> 1, r, pos);
}
int segment_query_cnt(int i, int j, int l, int r, int ql) {
    if (ql <= l) return node[j].cnt - node[i].cnt;
    if (node[i].cnt == node[j].cnt) return 0;
    int res = segment_query_cnt(node[i].rs, node[j].rs, l + r + 2 >> 1, r, ql);
    if (ql <= l + r >> 1) res += segment_query_cnt(node[i].ls, node[j].ls, l, l + r >> 1, ql);
    return res;
}
int segment_query_next(int i, int l, int r, int ql) {
    if (!node[i].cnt) return 0;
    if (l == r) return l;
    int res = 0;
    if (ql <= l + r >> 1) res = segment_query_next(node[i].ls, l, l + r >> 1, ql);
    if (!res) res = segment_query_next(node[i].rs, l + r + 2 >> 1, r, ql);
    return res;
}
inline int min_dep(int u, int v) {
    return dep[u] < dep[v] ? u : v;
}
inline int get_lca(int u, int v) {
    int l = ep[u], r = ep[v];
    if (l > r) swap(l, r);
    int j = lg2[r - l + 1], *ej = ev[j];
    return min_dep(ej[l], ej[r - (1 << j) + 1]);
}
inline int get_sec_lca(int l, int r) {
    int j = lg2[r - l + 1], *aj = av[j];
    return get_lca(aj[l], aj[r - (1 << j) + 1]);
}
void dfs(int u, int fa) {
    dep[u] = dep[fa] + 1;
    ev[0][++ E] = u, ep[u] = E;
    aprt[u] = aprt[fa];
    for (int i: ap[u]) {
        segment_modify(aprt[u], 1, M, i);
    }
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs(v, u), ev[0][++ E] = u;
        }
    }
}

int main() {
    N = read_int(), M = read_int(), Q = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int(), y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    for (int i = 1; i <= M; i ++) {
        ap[av[0][i] = read_int()].push_back(i);
    }
    dfs(1, 0);
    for (int i = 2, n = max(E, M); i <= n; i ++) {
        lg2[i] = lg2[i >> 1] + 1;
    }
    for (int j = 1; 1 << j <= E; j ++) {
        int *e0 = ev[j - 1], *e1 = ev[j];
        for (int i = 1; i + (1 << j) - 1 <= E; i ++) {
            e1[i] = min_dep(e0[i], e0[i + (1 << j - 1)]);
        }
    }
    for (int j = 1; 1 << j <= M; j ++) {
        int *a0 = av[j - 1], *a1 = av[j];
        for (int i = 1; i + (1 << j) - 1 <= M; i ++) {
            a1[i] = get_lca(a0[i], a0[i + (1 << j)]);
        }
    }
    for (int i = 1; i <= M; i ++) {
        int k = i - 1, x = av[0][i];
        for (int j = lg2[k]; j >= 0; j --) {
            k -= k >= 1 << j && dep[av[j][k - (1 << j) + 1]] >= dep[x] ? 1 << j : 0;
        }
        alrt[i] = alrt[i - 1], al[i] = k + 1;
        printf("i=%d, x=%d, al=%d\n", i, x, al[i]);
        segment_modify(alrt[i], 1, M, al[i]);
    }
    for (int i = 1, K; i <= Q; i ++) {
        long long ans = 0;
        if (K = read_int()) {
            int l = read_int(), r = read_int(), x = get_sec_lca(l, r);
            ans = segment_query_cnt(alrt[l - 1], alrt[r], 1, M, l);
            for (int k = 2; k <= K; k ++) {
                l = read_int(), r = read_int();
                int ll = segment_query_next(aprt[x], 1, M, l);
                if (ll && ll <= r) ans += segment_query_cnt(alrt[ll - 1], alrt[r], 1, M, l);
                x = get_lca(x, get_sec_lca(l, r));
            }
        }
        printf("%lld\n", ans);
    }
    return 0;
}