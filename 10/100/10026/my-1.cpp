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
const int MAX_Q = 600000 + 5;

int N, Q;
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
vector<int> et[MAX_N], qt[MAX_N];
int vis[MAX_N], vis_, siz[MAX_N], gc;
int qans[MAX_Q], tu[MAX_Q], td[MAX_Q], tver[MAX_Q], tlast[MAX_N], tc[MAX_Q];
int qn, vn;
pair<int,int> qnow[MAX_Q], vnow[MAX_Q];

void dfs_center(int u, int fa, int n) {
    int ms = 0;
    siz[u] = 1;
    for (int j = elast[u], v; j; j = enext[j]) {
        if (!vis[v = ey[j]] && v != fa) {
            dfs_center(v, u, n);
            siz[u] += siz[v];
            ms = max(ms, siz[v]);
        }
    }
    ms = max(ms, n - siz[u]);
    if (ms << 1 <= n) gc = u;
}
void dfs_init(int u, int fa, int jfa) {
    for (int j = elast[u], v; j; j = enext[j]) {
        if (!vis[v = ey[j]] && v != fa) {
            vector<int> &a = et[jfa >> 1], &b = et[j >> 1];
            for (int t: b) {
                tver[t] = v;
                if (!jfa) {
                    tu[t] = td[t] = t;
                } else {
                    int k = upper_bound(a.begin(), a.end(), t) - a.begin();
                    tu[t] = k < a.size() ? tu[a[k]] : 0;
                    td[t] = k > 0 ? td[a[k - 1]] : 0;
                }
            }
            if (b.size() && (tu[b[0]] || td[b.back()])) {
                dfs_init(v, u, j);
            }
        }
    }
}
void dfs_collect(int u, int fa, int jfa) {
    vector<int> &a = et[jfa >> 1];
    if (int tc = a.size() ? tu[a[0]] : 0) {
        for (int t: qt[u]) {
            if (tc <= t) {
                qnow[++ qn] = make_pair(t, tc);
            }
        }
    }
    tlast[u] = 0;
    for (int t: a) {
        if (td[t] && td[t] != tlast[u]) {
            vnow[++ vn] = make_pair(t, td[t]);
            tlast[u] = td[t];
        }
    }
    tlast[u] = 0;
    for (int j = elast[u], v; j; j = enext[j]) {
        if (!vis[v = ey[j]] && v != fa) {
            vector<int> &b = et[j >> 1];
            if (b.size() && (tu[b[0]] || td[b.back()])) {
                dfs_collect(v, u, j);
            }
        }
    }
}
void bit__modify(int p, int v) {
    for (; p >= 1; p -= p & -p) tc[p] += v;
}
int bit__query(int p) {
    int c = 0;
    for (; p <= Q; p += p & -p) c += tc[p];
    return c;
}
void conq_solve_one(int u, int fa, int jfa, int ty) {
    qn = vn = 0;
    if (!fa) {
        for (int t: qt[u]) qnow[++ qn] = make_pair(t, 1);
        vnow[++ vn] = make_pair(0, Q), tver[0] = u;
    }
    dfs_collect(u, fa, jfa);
    sort(qnow + 1, qnow + qn + 1);
    sort(vnow + 1, vnow + vn + 1);
    for (int i = 1, j = 1, v; i <= qn; i ++) {
        for (; j <= vn && vnow[j].first <= qnow[i].first; j ++) {
            v = tver[vnow[j].first];
            if (tlast[v]) bit__modify(tlast[v], -1);
            bit__modify(tlast[v] = vnow[j].second, 1);
        }
        qans[qnow[i].first] += ty * bit__query(qnow[i].second);
    }
    for (int j = 1, v; j <= vn; j ++) {
        v = tver[vnow[j].first];
        if (tlast[v]) bit__modify(tlast[v], -1);
        tlast[v] = 0;
    }
}
void conq_solve(int u, int n) {
    gc = 0, dfs_center(u, 0, n);
    vis[u = gc] = ++ vis_;
    dfs_init(u, 0, 0);
    conq_solve_one(u, 0, 0, 1);
    for (int j = elast[u], v; j; j = enext[j]) {
        if (!vis[v = ey[j]] && et[j >> 1].size()) {
            conq_solve_one(v, u, j, -1);
        }
    }
    for (int j = elast[u], v; j; j = enext[j]) {
        if (!vis[v = ey[j]]) {
            int sz = siz[v] < siz[u] ? siz[v] : n - siz[u];
            conq_solve(v, sz);
        }
    }
}

int main() {
    N = read_int(), Q = read_int();
    for (int i = 1, j = 2; i < N; i ++) {
        int x = read_int(), y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    for (int i = 1; i <= Q; i ++) {
        int op = read_int(), x = read_int();
        (op == 1 ? qt[x] : et[x]).push_back(i);
    }
    conq_solve(1, N);
    for (int i = 1; i <= Q; i ++) {
        if (qans[i]) {
            printf("%d\n", qans[i]);
        }
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}