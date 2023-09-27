// 点分治，但是算法是假的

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
const int MAX_N = 500000 + 5;

int T, Q, N;
int op[MAX_N][3], col[MAX_N];
int E, elast[MAX_N];
struct Edge {
    int y, z, next;
} e[MAX_N << 1];
i64 dis[20][MAX_N];
int lev[MAX_N], moth[MAX_N], siz[MAX_N], gc;

void add_edge(int x, int y, int z) {
    E ++, e[E].y = y, e[E].z = z, e[E].next = elast[x], elast[x] = E;
    E ++, e[E].y = x, e[E].z = z, e[E].next = elast[y], elast[y] = E;
}
void dfs_center(int u, int fa, int n) {
    int ms = 0;
    siz[u] = 1;
    for (int j = elast[u], v; j; j = e[j].next) {
        if ((v = e[j].y) != fa && lev[v] == -1) {
            dfs_center(v, u, n);
            siz[u] += siz[v];
            ms = max(ms, siz[v]);
        }
    }
    ms = max(ms, n - siz[u]);
    if (ms << 1 <= n) gc = u;
}
void dfs_collect(int u, int fa, i64 d[]) {
    for (int j = elast[u], v; j; j = e[j].next) {
        if ((v = e[j].y) != fa && lev[v] == -1) {
            d[v] = d[u] + e[j].z;
            dfs_collect(v, u, d);
        }
    }
}
void conq_build(int u, int n, int mo_) {
    gc = 0;
    dfs_center(u, 0, n);
    u = gc;
    printf("conq_build: u=%d, n=%d\n", u, n);
    lev[u] = mo_ ? lev[mo_] + 1 : 0;
    moth[u] = mo_;
    dis[lev[u]][u] = 0;
    dfs_collect(u, 0, dis[lev[u]]);
    for (int j = elast[u], v; j; j = e[j].next) {
        if (lev[v = e[j].y] == -1) {
            int sz = siz[v] < siz[u] ? siz[v] : n - siz[u];
            conq_build(v, sz, u);
        }
    }
    siz[u] = n;
}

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

typedef pair<i64,int> P;
typedef pair<P,P> PP;
const PP None = make_pair(make_pair(-1ll, 0), make_pair(-1ll, 0));
set<P> g[MAX_N], h;
PP gm[MAX_N];
i64 ans;

void print_all() {
    printf("print_all:\n");
    for (auto it = f.begin(); it != f.end(); it ++) {
        int y = it->first.first, c = it->first.second;
        printf("  f[y=%d,c=%d] = ", y, c);
        PQ f_ = it->second;
        for (i64 d; !f_.empty(); f_.erase(d)) {
            printf("%lld,", d = f_.top());
        }
        printf("\n");
    }
    for (int i = 1; i <= N; i ++) {
        printf("  g[%d] = ", i);
        for (auto p: g[i]) {
            printf("(%lld,%d) ", p.first, p.second);
        }
        printf("\n");
    }
    if (1) {
        printf("  h = ");
        for (auto p: h) {
            printf("(%lld,%d) ", p.first, p.second);
        }
        printf("\n");
    }
    printf("---\n\n");
}
i64 get_sum(const PP &p) {
    return p.second.first == -1 ? -1 : p.first.first + p.second.first;
}
PP get_max2(const set<P> &s) {
    PP res = None;
    if (s.size() >= 1) {
        auto it = s.rbegin();
        res.first = *it;
        if (s.size() >= 2) {
            res.second = *++ it;
        }
    }
    return res;
}
void modify_add(int x) {
    int c = col[x];
    for (int y = x; y; y = moth[y]) {
        i64 d = dis[lev[y]][x];
        PQ &f_ = f[make_pair(y, c)];
        i64 fm0 = f_.top();
        f_.insert(d);
        i64 fm1 = f_.top();
        if (fm0 != fm1) {
            if (fm0 != -1) g[y].erase(make_pair(fm0, c));
            g[y].insert(make_pair(fm1, c));
            auto gm1 = get_max2(g[y]);
            if (gm1 != gm[y]) {
                i64 gv0 = get_sum(gm[y]);
                i64 gv1 = get_sum(gm1);
                if (gv0 != -1) h.erase(make_pair(gv0, y));
                if (gv1 != -1) h.insert(make_pair(gv1, y));
                gm[y] = gm1;
            }
        }
    }
    ans = h.empty() ? 0 : h.rbegin()->first;
}
void modify_color(int x, int c) {
    int c_ = col[x];
    col[x] = c;
    for (int y = x; y; y = moth[y]) {
        i64 d = dis[lev[y]][x], flag = 0;
        if (1) {
            PQ &f_ = f[make_pair(y, c_)];
            i64 fm0 = f_.top();
            f_.erase(d);
            i64 fm1 = f_.top();
            if (fm0 != fm1) {
                flag = 1;
                g[y].erase(make_pair(fm0, c_));
                if (fm1 != -1) g[y].insert(make_pair(fm1, c_));
            }
        }
        if (1) {
            PQ &f_ = f[make_pair(y, c)];
            i64 fm0 = f_.top();
            f_.insert(d);
            i64 fm1 = f_.top();
            if (fm0 != fm1) {
                flag = 1;
                if (fm0 != -1) g[y].erase(make_pair(fm0, c));
                g[y].insert(make_pair(fm1, c));
            }
        }
        if (flag) {
            auto gm1 = get_max2(g[y]);
            if (gm1 != gm[y]) {
                i64 gv0 = get_sum(gm[y]);
                i64 gv1 = get_sum(gm1);
                if (gv0 != -1) h.erase(make_pair(gv0, y));
                if (gv1 != -1) h.insert(make_pair(gv1, y));
                gm[y] = gm1;
            }
        }
    }
    ans = h.empty() ? 0 : h.rbegin()->first;
}

void __main() {
    Q = read_int();
    col[1] = read_int();
    N = 1, E = 0;
    for (int i = 1; i <= Q; i ++) {
        int op_ = op[i][0] = read_int();
        if (op_ == 0) {
            op[i][1] = ++ N;
            int x = read_int();
            col[N] = read_int();
            int z = read_int();
            printf("add_edge: (%d,%d,%d)\n", x, N, z);
            add_edge(x, N, z);
        } else {
            op[i][1] = read_int();
            op[i][2] = read_int();
        }
    }
    for (int i = 1; i <= N; i ++) {
        lev[i] = -1;
        gm[i] = None;
    }
    conq_build(1, N, 0);

    printf("N=%d\n", N);
    for (int i = 1; i <= N; i ++) {
        printf("i=%d, mo=", i);
        for (int y = moth[i]; y; y = moth[y]) {
            printf("(y=%d,dis=%lld), ", y, dis[lev[y]][i]);
        }
        printf("\n");
    }
    printf("\n\n");


    modify_add(1);
    print_all();
    for (int i = 1; i <= Q; i ++) {
        int x = op[i][1], c = op[i][2];
        if (op[i][0] == 0) {
            modify_add(x);
        } else {
            modify_color(x, c);
        }
        printf("%lld\n", ans);
        print_all();
    }
    
    for (int i = 1; i <= N; i ++) {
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
    return 0;
}