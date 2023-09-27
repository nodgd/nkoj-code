// 边分治，已经调通了大样例，但是WA+TLE+MLE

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
const int MAX_N = 1000000 + 5;
typedef pair<i64,int> P;

// 离线边分治的一坨
int T, Q, N;
int op_x[MAX_N], op_c[MAX_N], col[MAX_N];
vector<pair<int,int>> son[MAX_N];
int E, elast[MAX_N];
struct Edge {
    int y, z, next;
} e[MAX_N << 1];
i64 dis[20][MAX_N];
bitset<MAX_N> anc[20];
int gc_edge, gc_temp, siz[MAX_N];
int mo_v[MAX_N], mo_e[MAX_N], lev[MAX_N];

// 分治树上要存的一坨
struct PQ {
    priority_queue<i64> a, b;
    void __maintain() {
        for (; !a.empty() && !b.empty() && a.top() == b.top(); a.pop(), b.pop());
    }
    void insert(i64 v) {
        a.push(v);
    }
    void erase(i64 v) {
        b.push(v);
    }
    i64 top() {
        __maintain();
        return a.empty() ? -1 : a.top();
    }
    bool empty() {
        __maintain();
        return a.empty();
    }
};
map<pair<int,int>,PQ> f;
set<P> g[MAX_N << 1], h;
i64 gm[MAX_N], ans;

void add_edge(int x, int y, int z) {
    // printf("add_edge: x=%d, y=%d, z=%d\n", x, y, z);
    lev[E >> 1] = -1, gm[E] = -1, gm[E + 1] = -1;
    e[E].y = y, e[E].z = z, e[E].next = elast[x], elast[x] = E, E ++;
    e[E].y = x, e[E].z = z, e[E].next = elast[y], elast[y] = E, E ++;
}
void dfs_center(int u, int fa, int n) {
    siz[u] = 1;
    for (int j = elast[u], v; j; j = e[j].next) {
        if (lev[j >> 1] == -1 && (v = e[j].y) != fa) {
            dfs_center(v, u, n);
            siz[u] += siz[v];
            int t = abs(siz[v] * 2 - n);
            if (gc_temp > t) {
                gc_temp = t;
                gc_edge = j >> 1;
            }
        }
    }
}
void dfs_collect(int u, int fa, i64 d, int a, int l) {
    dis[l][u] = d, anc[l][u] = a;
    for (int j = elast[u], v; j; j = e[j].next) {
        if (lev[j >> 1] == -1 && (v = e[j].y) != fa) {
            dfs_collect(v, u, d + e[j].z, a, l);
        }
    }
}
void conq_build(int u, int n, int mo) {
    if (n == 1) {
        mo_v[u] = mo;
        return;
    }
    gc_edge = 0;
    gc_temp = 1e9;
    dfs_center(u, 0, n);
    int i = gc_edge, v;
    // printf("conq_build: u=%d, i=%d, u=%d,v=%d, n=%d\n", u, i, e[i << 1].y, e[i << 1 | 1].y, n);
    // fflush(stdout);
    if (n <= 0) exit(0);
    u = e[i << 1 | 0].y;
    v = e[i << 1 | 1].y;
    mo_e[i] = mo;
    lev[i] = mo ? lev[mo] + 1 : 0;
    int l = lev[i];
    dfs_collect(u, v, 0, 0, l);
    dfs_collect(v, u, 0, 1, l);
    int szu = siz[u] < siz[v] ? siz[u] : n - siz[v];
    conq_build(u, szu, i);
    conq_build(v, n - szu, i);
}

void print_all() {
    return;
    printf("print_all:\n");
    for (auto it = f.begin(); it != f.end(); it ++) {
        printf("  f[i=%d,c=%d] = ", it->first.first, it->first.second);
        PQ pq = it->second;
        for (i64 t; !pq.empty(); pq.erase(t)) {
            printf("%d,", t = pq.top());
        }
        printf("\n");
    }
    for (int i = 1; i < N; i ++) {
        int u = e[i << 1 | 0].y;
        int v = e[i << 1 | 1].y;
        printf("g[i=%d, u=%d,v=%d] = ", i << 1 | 0, u, v);
        for (auto t: g[i << 1 | 0]) {
            printf("(%lld,%d) ", t.first, t.second);
        }
        printf("\n");
        printf("g[i=%d, u=%d,v=%d] = ", i << 1 | 1, u, v);
        for (auto t: g[i << 1 | 1]) {
            printf("(%lld,%d) ", t.first, t.second);
        }
        printf("\n");
    }
    if (1) {
        printf("h = ");
        for (auto t: h) {
            printf("(%lld,%d) ", t.first, t.second);
        }
        printf("\n");
    }
    printf("----\n\n");

}
i64 get_max(const set<P> &s0, const set<P> &s1) {
    if (s0.empty() || s1.empty()) return -1;
    auto i = s0.rbegin(), j = s1.rbegin(), ii = i, jj = j;
    if (i->second != j->second) return i->first + j->first;
    i64 res = -1;
    if (s0.size() >= 2) res = max(res, (++ ii)->first + j->first);
    if (s1.size() >= 2) res = max(res, i->first + (++ jj)->first);
    return res;
}
void modify(int x, int c) {
    int c_ = col[x];
    col[x] = c;
    // printf("modify: x=%d, c_=%d, c=%d\n", x, c_, c);
    for (int i_ = mo_v[x]; i_; i_ = mo_e[i_]) {
        int i = i_ << 1 | (int)anc[lev[i_]][x], flag = 0;
        i64 d = dis[lev[i_]][x];

        auto modify_fg = [&] (int c, int ty) {
            PQ &f_ = f[make_pair(i, c)];
            i64 fm0 = f_.top();
            ty == 1 ? f_.insert(d) : f_.erase(d);
            i64 fm1 = f_.top();
            if (fm0 == fm1) return;
            flag = 1;
            if (fm0 != -1) g[i].erase(make_pair(fm0, c));
            if (fm1 != -1) g[i].insert(make_pair(fm1, c));
        };
        auto modify_h = [&] () {
            i64 gm0 = gm[i_];
            i64 gm1 = get_max(g[i], g[i ^ 1]);
            if (gm1 != -1) gm1 += e[i].z;
            if (gm1 == gm[i_]) return;
            gm[i_] = gm1;
            if (gm0 != -1) h.erase(make_pair(gm0, i_));
            if (gm1 != -1) h.insert(make_pair(gm1, i_));
        };
        if (c_) modify_fg(c_, -1);
        if (c) modify_fg(c, 1);
        if (flag) modify_h();
    }
    ans = h.empty() ? 0 : h.rbegin()->first;
}

void __main() {
    Q = read_int();
    int col_1 = read_int();
    N = 1, E = 2;
    for (int i = 1; i <= Q; i ++) {
        int op = read_int();
        if (op == 0) {
            int fa = read_int();
            op_x[i] = ++ N;
            op_c[i] = read_int();
            int z = read_int();
            son[fa].push_back(make_pair(N, z));
        } else {
            op_x[i] = read_int();
            op_c[i] = read_int();
        }
    }
    // printf("N=%d\n", N);
    for (int i = 1, N_ = N; i <= N_; i ++) {
        if (son[i].size() == 1) {
            add_edge(i, son[i][0].first, son[i][0].second);
        } else if (son[i].size() >= 2) {
            for (int j = 0; j < (int)son[i].size(); j += 2) {
                pair<int,int> x = son[i][j ++], y = son[i][j ++];
                int p = j < (int)son[i].size() ? ++ N : i;
                add_edge(p, x.first, x.second);
                add_edge(p, y.first, y.second);
                if (p != i) son[i].push_back(make_pair(p, 0));
            }
        }
        son[i].clear();
    }
    // printf("N=%d, E=%d\n", N, E);

    conq_build(1, N, 0);

    // printf("N=%d\n", N);
    // for (int i = 1; i <= N; i ++) {
    //     printf("i=%d, mo=", i);
    //     for (int j = mo_v[i]; j; j = mo_e[j]) {
    //         int u = e[j << 1].y;
    //         int v = e[j << 1 | 1].y;
    //         i64 d = dis[lev[j]][i];
    //         int a = anc[lev[j]][i];
    //         printf("(j=%d,u=%d,v=%d, dis=%lld,anc=%d)  ", j, u, v, d, a);
    //     }
    //     printf("\n");
    // }
    // printf("\n\n");

    modify(1, col_1);
    // print_all();
    for (int i = 1; i <= Q; i ++) {
        modify(op_x[i], op_c[i]);
        // print_all();
        printf("%lld\n", ans);
    }

    for (int i = 1; i <= N; i ++) {
        col[i] = 0;
        elast[i] = 0;
        g[i].clear();
    }
    f.clear();
    h.clear();
}

int main() {
    for (T = read_int(); T --; ) {
        __main();
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}