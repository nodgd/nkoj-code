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

int T, N, Q;
vector<int> son[MAX_N];

struct Vsec { int l, r, v; };
int V, vr[MAX_N << 1];
vector<Vsec> va[MAX_N];
vector<int> vq[MAX_N];
int qx[MAX_N];
i64 qans[MAX_N], vans[MAX_N];

const int Bs = 337;
const int MAX_BN = MAX_N / Bs + 5;

int bid[MAX_BN], Btot;
struct Block {
    int L, R, prev;
    stack<int> lazy;
    int v[Bs + 5], p[Bs + 5];
    i64 s[Bs + 5];
    inline int get_lazy() const {
        return lazy.empty() ? 0 : lazy.top();
    }
} b[MAX_N + MAX_BN];

int block_copy(int k) {
    int kk = ++ Btot;
    Block &b0 = b[k], &b1 = b[kk];
    b1.L = b0.L, b1.R = b0.R, b1.prev = k;
    for (; !b1.lazy.empty(); b1.lazy.pop());
    int n = b0.R - b0.L, lz = b0.get_lazy();
    for (int j = 0; j <= n; j ++) {
        b1.v[j] = max(b0.v[j], lz);
        b1.p[j] = b0.p[j];
    }
    return kk;
}
void block_modify(Block &bk, int ml, int mr, int mv) {
    static int n0, v0[Bs + 5], p0[Bs + 5];
    static int n1, v1[Bs + 5], p1[Bs + 5];
    int n = bk.R - bk.L, *v = bk.v, *p = bk.p;
    n0 = n1 = 0;
    for (int j = 0; j <= n; j ++) {
        if (ml <= p[j] && p[j] <= mr) {
            v0[n0] = max(v[j], mv), p0[n0 ++] = p[j];
        } else {
            v1[n1] = v[j], p1[n1 ++] = p[j];
        }
    }
    n = 0;
    for (int i = 0, j = 0; i < n0 || j < n1; n ++) {
        if (i < n0 && (j == n1 || v0[i] < v1[j])) {
            v[n] = v0[i], p[n] = p0[i ++];
        } else {
            v[n] = v1[j], p[n] = p1[j ++];
        }
    }
}
void block_initsum(int k) {
    int n = b[k].R - b[k].L, *v = b[k].v;
    i64 *s = b[k].s;
    s[n + 1] = 0;
    for (int j = n; j >= 0; j --) {
        s[j] = s[j + 1] + vr[v[j]];
    }
}

void blocks_modify(vector<Vsec> &a, int Btot_) {
    int na = a.size();
    for (int i = 0, j = 0; i * Bs <= Q; i ++) {
        int k = bid[i];
        for (; j < na && a[j].r < b[k].L; j ++);
        for (; j < na && a[j].l <= b[k].R; j ++) {
            if (a[j].l <= b[k].L && b[k].R <= a[j].r) {
                if (a[j].v >= b[k].get_lazy()) {
                    b[k].lazy.push(a[j].v);
                }
            } else {
                if (k <= Btot_) k = block_copy(k);
                block_modify(b[k], a[j].l, a[j].r, a[j].v);
            }
            if (a[j].r >= b[k].R) break;
        }
        if (bid[i] != k) block_initsum(bid[i] = k);
    }
}
void blocks_backup(vector<Vsec> &a, int Btot_) {
    int na = a.size();
    for (int i = 0, j = 0; i * Bs <= Q; i ++) {
        int k = bid[i];
        if (k > Btot_) {
            bid[i] = k = b[k].prev;
        } else {
            for (; j < na && a[j].r < b[k].L; j ++);
            if (a[j].v == b[k].get_lazy()) b[k].lazy.pop();
        }
    }
}
i64 blocks_query(int qt) {
    i64 res = 0;
    for (int i = 0; i * Bs <= qt; i ++) {
        int k = bid[i], n = b[k].R - b[k].L, lz = b[k].get_lazy();
        if (b[k].R <= qt) {
            int l = 0, r = n + 1, m, *v = b[k].v;
            for (; l < r; lz <= v[m = l + r >> 1] ? r = m : l = m + 1);
            res += 1ll * l * vr[lz] + b[k].s[l];
        } else {
            int *v = b[k].v, *p = b[k].p;
            for (int j = 0; j <= n; j ++) {
                res += p[j] <= qt ? vr[max(v[j], lz)] : 0;
            }
        }
    }
    return res;
}

void dfs_solve(int u) {
    int Btot_ = Btot;
    blocks_modify(va[u], Btot_);
    for (int t: vq[u]) qans[t + 1] = blocks_query(t);
    vans[u] = blocks_query(Q);
    for (int v: son[u]) dfs_solve(v);
    blocks_backup(va[u], Btot_);
    Btot = Btot_;
}
int main() {
    T = read_int();
    for (; T --; ) {
        N = read_int(), Q = read_int();
        for (int i = 2; i <= N; i ++) {
            son[read_int()].push_back(i);
        }
        for (int i = 1, v; i <= N; i ++) {
            vr[++ V] = v = read_int();
            va[i].push_back((Vsec){1, Q, v});
        }
        for (int i = 1, op, x, v; i <= Q; i ++) {
            if ((op = read_int()) == 1) {
                x = read_int(), vr[++ V] = v = read_int();
                i == 1 ? va[x].pop_back(), 0 : va[x].back().r = i - 1;
                va[x].push_back((Vsec){i, Q, v});
            } else {
                vq[qx[i] = read_int()].push_back(i - 1);
            }
        }
        sort(vr + 1, vr + 1 + V);
        V = unique(vr + 1, vr + 1 + V) - vr - 1;
        for (int i = 1; i <= N; i ++) {
            for (Vsec &a: va[i]) {
                a.v = lower_bound(vr + 1, vr + 1 + V, a.v) - vr;
            }
        }
        for (int i = 0; i * Bs <= Q; i ++) {
            Btot = bid[i] = i;
            Block &bi = b[i];
            bi.L = max(1, i * Bs);
            bi.R = min(Q, (i + 1) * Bs - 1);
            bi.prev = -1;
            for (; !bi.lazy.empty(); bi.lazy.pop());
            int n = bi.R - bi.L;
            for (int j = 0; j <= n; j ++) {
                bi.v[j] = 0;
                bi.p[j] = bi.L + j;
                bi.s[j] = 0;
            }
        }
        dfs_solve(1);
        for (int i = 1; i <= Q; i ++) {
            if (qx[i]) {
                printf("%lld\n", qans[i]);
            }
        }
        for (int i = 1; i <= N; i ++) {
            printf("%lld\n", vans[i]);
        }

        V = 0;
        for (int i = 1; i <= N; i ++) {
            va[i].clear(), vq[i].clear(), son[i].clear();
        }
        for (int i = 1; i <= Q; i ++) {
            qx[i] = 0, qans[i] = 0;
        }
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}