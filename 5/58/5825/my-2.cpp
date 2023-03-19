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

char wb[BUFFER_SIZE], *wp = wb;
inline void write_flush() {
    fwrite(wb, 1, wp - wb, stdout);
    wp = wb;
}
inline void write_char(char c) {
    *wp ++ = c;
    if (wp == wb + BUFFER_SIZE) {
        write_flush();
    }
}
inline void write_int(int x) {
    if (x == 0) {
        write_char('0');
    } else if (x < 0) {
        write_char('-');
        x = -x;
    }
    static char b[32], i;
    for (i = 1; x; i ++) {
        b[i] = x % 10 + '0';
        x /= 10;
    }
    for (i --; i; i --) {
        write_char(b[i]);
    }
}

typedef long long i64;
const int MAX_N = 500000 + 5;
const i64 INF64 = 1e18;

int T, N, Q, ans;
int col[MAX_N], opt[MAX_N][2];
int E, elast[MAX_N];
struct Edge {
    int y, z, next;
} e[MAX_N << 1];

int fath[MAX_N], siz[MAX_N], dep[MAX_N], son[MAX_N], anc[MAX_N];
int zfa[MAX_N], dfn[MAX_N][2], dfn_, ver[MAX_N];
int bsc[MAX_N], bfn[MAX_N];


typedef pair<i64,int> Pair;
void update_pair(Pair &a1, Pair &a2, Pair b1, Pair b2, i64 t) {
    b1.first += t, b2.first += t;
    if (a1 < b1) {
        if (a1.second != b1.second) a2 = a1;
        a1 = b1;
    }
    if (a1.second != b1.second && a2 < b1) a2 = b1;
    if (a1.second != b2.second && a2 < b2) a2 = b2;
}

namespace LightChild {
    struct SegmentNode {
        Pair mx1, mx2;
    } node_[MAX_N << 1];
    struct LightLeafTree {
        SegmentNode *node;
        int n;

    } seg[MAX_N];
    void update(int l, int r) {
        int mid = l + r >> 1;
        auto &p = node[l + r | l != r];
        auto &ls = node[l + mid | l != mid];
        auto &rs = node[mid + 1 + r | mid + 1 != r];


    }

}

struct SegmentNode {
    Pair l1, l2, r1, r2;
    i64 max, sum;
    void init(int v) {
        auto i = pq[v].end();
        l1 = r1 = pq[v].size() >= 1 ? *-- i : make_pair(-INF64, 0);
        l2 = r2 = pq[v].size() >= 2 ? *-- i : make_pair(-INF64, 0);
        max = 0;
        if (col[v]) {
            sum = zfa[v];
            l1.first += sum;
            l2.first += sum;
        } else {
            sum = -INF64;
            l1.first = -INF64;
            l2.first = -INF64;
        }
    }
} node_[MAX_N << 1];

struct SegmentTree {
    SegmentNode *node;
    int *ver, n;
    void update(int l, int r){
        int mid = l + r >> 1;
        auto &p = node[l + r | l != r];
        auto &ls = node[l + mid | l != mid];
        auto &rs = node[mid + 1 + r | mid + 1 != r];
        p.l1 = ls.l1, p.l2 = ls.l2;
        update_pair(p.l1, p.l2, rs.l1, rs.l2, ls.sum);
        p.r1 = rs.r1, p.r2 = rs.r2;
        update_pair(p.r1, p.r2, ls.r1, ls.r2, rs.sum);
        p.max = max(ls.max, rs.max);
        i64 tmp = ls.r1.second != rs.l1.second ? 
            ls.r1.first + rs.l1.first :
            max(ls.r2.first + rs.l1.first, ls.r1.first + rs.l2.first);
        printf("    update_pair: ls.max=%lld, rs.max=%lld, tmp=%lld\n", ls.max, rs.max, tmp);
        printf("    ls.r1=%lld,%d,  ls.r2=%lld,%d\n", ls.r1.first, ls.r1.second, ls.r2.first, ls.r2.second);
        printf("    rs.l1=%lld,%d,  rs.l2=%lld,%d\n", rs.l1.first, rs.l1.second, rs.l2.first, rs.l2.second);
        p.max = max(p.max, tmp);
        p.sum = max(ls.sum + rs.sum, -INF64);
    }
    void build(int l, int r) {
        int i = l + r | l != r, mid = l + r >> 1;
        if (l == r) {
            node[i].init(ver[l]);

            auto &p = node[l + r | l != r];
            printf("[l=%d,r=%d] sum=%lld, max=%lld\n  l1=%lld,%d,  l2=%lld,%d\n  r1=%lld,%d,  r2=%lld,%d\n",
                l, r, p.sum, p.max, 
                p.l1.first, p.l1.second, p.l2.first, p.l2.second,
                p.r1.first, p.r1.second, p.r2.first, p.r2.second
            );
            fflush(stdout);
            return;
        }
        build(l, mid);
        build(mid + 1, r);
        update(l, r);
    }
    void modify(int l, int r, int mp) {
        int i = l + r | l != r, mid = l + r >> 1;
        if (l == r) {
            node[i].init(ver[l]);

            auto &p = node[l + r | l != r];
            printf("[l=%d,r=%d] sum=%lld, max=%lld\n  l1=%lld,%d,  l2=%lld,%d\n  r1=%lld,%d,  r2=%lld,%d\n",
                l, r, p.sum, p.max, 
                p.l1.first, p.l1.second, p.l2.first, p.l2.second,
                p.r1.first, p.r1.second, p.r2.first, p.r2.second
            );
            fflush(stdout);
            return;
        }
        mp <= mid ?
        modify(l, mid, mp) :
        modify(mid + 1, r, mp);
        update(l, r);
        
        auto &p = node[l + r | l != r];
        printf("[l=%d,r=%d] sum=%lld, max=%lld\n  l1=%lld,%d,  l2=%lld,%d\n  r1=%lld,%d,  r2=%lld,%d\n",
            l, r, p.sum, p.max, 
            p.l1.first, p.l1.second, p.l2.first, p.l2.second,
            p.r1.first, p.r1.second, p.r2.first, p.r2.second
        );
        fflush(stdout);
    }
    const SegmentNode& get_root() {
        return node[0 + n - 1 | 0 != n - 1];
    }
} seg[MAX_N];




void add_edge(int x, int y, int z) {
    e[E].y = y, e[E].z = z, e[E].next = elast[x], elast[x] = E ++;
    e[E].y = x, e[E].z = z, e[E].next = elast[y], elast[y] = E ++;
}

void dfs_tcp_1(int u, int fa) {
    fath[u] = fa, siz[u] = 1, dep[u] = dep[fa] + 1, son[u] = 0;
    // printf("u=%d, fa=%d\n", u, fa);
    // fflush(stdout);
    for (int j = elast[u], v; j; j = e[j].next) {
        if ((v = e[j].y) != fa) {
            zfa[v] = e[j].z;
            dfs_tcp_1(v, u);
            siz[u] += siz[v];
            son[u] = siz[son[u]] < siz[v] ? v : son[u];
        }
    }
}
void dfs_tcp_2(int u, int anc_) {
    anc[u] = anc_, ver[dfn[u][0] = ++ dfn_] = u;
    for (int j = elast[u], v, &c = bsc[u] = 0; j; j = e[j].next) {
        if ((v = e[j].y) != fath[u] && v != son[u]) {
            bfn[v] = ++ c;
        }
    }
    if (son[u]) dfs_tcp_2(son[u], anc_);
    for (int j = elast[u], v; j; j = e[j].next) {
        if ((v = e[j].y) != fath[u] && v != son[u]) {
            dfs_tcp_2(v, v);
        }
    }
    dfn[u][1] = dfn_;
}

void modify_color(int v, int c) {
    printf("modify_color: v=%d, c=%d,  col[v]=%d\n", v, c, col[v]);
    printf("  pq[%d]=", v);
    for (auto t: pq[v]) printf("(%lld,%d) ", t.first, t.second);
    printf("\n");
    fflush(stdout);

    if (col[v]) pq[v].erase(pq[v].find(make_pair(0ll, col[v])));
    col[v] = c;
    pq[v].insert(make_pair(0ll, col[v]));

    printf("modify_color: v=%d, c=%d,  col[v]=%d\n", v, c, col[v]);
    printf("  pq[%d]=", v);
    for (auto t: pq[v]) printf("(%lld,%d) ", t.first, t.second);
    printf("\n");
    fflush(stdout);
    for (int u; u = anc[v], v; v = fath[u]) {

        // printf("v=%d, u=%d\n", v, u);
        // fflush(stdout);


        auto &p = seg[u].get_root();
        if (fath[u]) {

            // printf("p.l1=%lld,%d, p.l2=%lld,%d\n", p.l1.first, p.l1.second, p.l2.first, p.l2.second);
            // printf("  pq[fath[u]=%d]=", fath[u]);
            // for (auto t: pq[fath[u]]) printf("(%lld,%d) ", t.first, t.second);
            // printf("\n");
            // fflush(stdout);

            if (p.l1.first >= 0) pq[fath[u]].erase(pq[fath[u]].find(p.l1));
            if (p.l2.first >= 0) pq[fath[u]].erase(pq[fath[u]].find(p.l2));
        }
        seg[u].modify(0, seg[u].n - 1, dep[v] - dep[u]);

        // printf("v=%d, u=%d, seg=\n", v, u);
        // seg[u].print(0, seg[u].n - 1);

        if (fath[u]) {
            if (p.l1.first >= 0) pq[fath[u]].insert(p.l1);
            if (p.l2.first >= 0) pq[fath[u]].insert(p.l2);
        }
    }
}

int main() {
    fprintf(stderr, "sizeof(node_)=%d\n", sizeof(node_));
    for (T = read_int(); T --; ) {
        Q = read_int(), col[1] = read_int();
        N = 1, E = 2, dfn_ = 0;
        for (int i = 1; i <= Q; i ++) {
            int op = read_int(), x = read_int();
            if (op == 0) {
                opt[i][0] = ++ N;
                opt[i][1] = read_int();
                add_edge(x, N, read_int());
            } else {
                opt[i][0] = x;
                opt[i][1] = read_int();
            }
        }

        dfs_tcp_1(1, 0);
        dfs_tcp_2(1, 1);

        pq[1].insert(make_pair(0ll, col[1]));


        for (int i = N; i >= 1; i --) {
            if (son[ver[i]]) continue;

            int v = ver[i], u = anc[v];
            seg[u].node = node_ + dfn[u][0] * 2;
            seg[u].ver = ver + dfn[u][0];
            seg[u].n = dep[v] - dep[u] + 1;
            seg[u].build(0, seg[u].n - 1);
            if (!fath[u]) continue;
            auto &p = seg[u].get_root();
            if (p.l1.first >= 0) pq[fath[u]].insert(p.l1);
            if (p.l2.first >= 0) pq[fath[u]].insert(p.l2);
        }
        for (int i = 1; i <= Q; i ++) {
            modify_color(opt[i][0], opt[i][1]);
            printf("%lld\n", seg[1].get_root().max);
        }
        for (int i = 1; i <= N; i ++) {
            elast[i] = col[i] = 0;
            pq[i].clear();
        }
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}