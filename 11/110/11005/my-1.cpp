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
template<typename Ty>
inline void write_int(Ty x) {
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


const int MAX_N = 300000 + 5;
const int INF32 = 1e9;
mt19937 Rand(12345);

int N, Q, Ty, P;
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int siz[MAX_N], gc, lev[MAX_N], moth[MAX_N], dfn[20][MAX_N][2], dfn_[20];

i64 ans_sum;
vector<int> ans_id;

void dfs_center(int u, int fa, int n) {
    int ms = 0;
    siz[u] = 1;
    for (int j = elast[u], v; j; j = enext[j]) {
        if (lev[v = ey[j]] == -1 && v != fa) {
            dfs_center(v, u, n);
            siz[u] += siz[v];
            ms = max(ms, siz[v]);
        }
    }
    ms = max(ms, n - siz[u]);
    if (ms << 1 <= n) gc = u;
}
void dfs_collect(int u, int fa, int dfn[][2], int &dfn_) {
    dfn[u][0] = ++ dfn_;
    for (int j = elast[u], v; j; j = enext[j]) {
        if (lev[v = ey[j]] == -1 && v != fa) {
            dfs_collect(v, u, dfn, dfn_);
        }
    }
    dfn[u][1] = dfn_;
}
void conq_build(int u, int n, int mo) {
    gc = 0, dfs_center(u, 0, n);
    u = gc, moth[u] = mo, lev[u] = lev[mo] + 1;
    dfs_collect(u, 0, dfn[lev[u]], dfn_[lev[u]]);
    for (int j = elast[u], v; j; j = enext[j]) {
        if (lev[v = ey[j]] == -1) {
            conq_build(v, siz[v] < siz[u] ? siz[v] : n - siz[u], u);
        }
    }
    siz[u] = n;
}
int get_conq_lca(int x, int y) {
    if (lev[x] < lev[y]) swap(x, y);
    for (; lev[x] > lev[y]; x = moth[x]);
    for (; x != y; x = moth[x], y = moth[y]);
    return x;
}

inline void umin(int &a, int b) {
    a = a > b ? b : a;
}
struct TreapNode {
    int son[2], up, dfn, val, cnt, min, lazy;
    void add(int t) {
        val += t, min += t, lazy += t;
        lazy = max(lazy, -INF32);
    }
} node[MAX_N << 1];
struct Treap {
    int root;
    int __cmp(int i, int j) {
        return node[i].dfn < node[j].dfn || node[i].dfn == node[j].dfn && i < j;
    }
    void __update(int i) {
        node[i].cnt = 1;
        node[i].min = node[i].val;
        if (int ls = node[i].son[0]) {
            node[i].cnt += node[ls].cnt;
            umin(node[i].min, node[ls].min);
        }
        if (int rs = node[i].son[1]) {
            node[i].cnt += node[rs].cnt;
            umin(node[i].min, node[rs].min);
        }
    }
    void __pushdown(int i) {
        int lz = node[i].lazy;
        if (!lz) return;
        node[i].lazy = 0;
        if (int ls = node[i].son[0]) node[ls].add(lz);
        if (int rs = node[i].son[1]) node[rs].add(lz);
    }
    void __rotate(int &i, int c) {
        int j = node[i].son[c];
        node[i].son[c] = node[j].son[c ^ 1];
        node[j].son[c ^ 1] = i;
        node[j].cnt = node[i].cnt;
        node[j].min = node[i].min;
        __update(i), i = j;
    }
    void __insert(int &i, int j) {
        if (!i) return __update(i = j);
        __pushdown(i);
        node[i].cnt ++;
        umin(node[i].min, node[j].val);
        int c = __cmp(i, j);
        __insert(node[i].son[c], j);
        if (node[i].up > node[node[i].son[c]].up) {
            __rotate(i, c);
        }
    }
    void insert(int j, int dfn, int val) {
        node[j].dfn = dfn;
        node[j].val = val;
        node[j].up = Rand() >> 1;
        __insert(root, j);
    }
    int __merge(int i, int j) {
        if (!i || !j) return i + j;
        if (node[i].up < node[j].up) {
            __pushdown(i);
            node[i].son[1] = __merge(node[i].son[1], j);
            return __update(i), i;
        } else {
            __pushdown(j);
            node[j].son[0] = __merge(i, node[j].son[0]);
            return __update(j), j;
        }
    }
    void __modify(int &i, int l, int r, int ml, int mr, int mv) {
        if (!i || mr < l || r < ml) return;
        if (ml <= l && r <= mr) {
            ans_sum += 1ll * mv * node[i].cnt;
            return node[i].add(mv);
        }
        if (ml <= node[i].dfn && node[i].dfn <= mr) {
            ans_sum += mv, node[i].val += mv;
        }
        __pushdown(i);
        if (ml <= node[i].dfn) __modify(node[i].son[0], l, node[i].dfn, ml, mr, mv);
        if (mr >= node[i].dfn) __modify(node[i].son[1], node[i].dfn, r, ml, mr, mv);
        __update(i);
    }
    void modify(int l, int r, int ml, int mr, int mv) {
        if (!root) return;
        __modify(root, l, r, ml, mr, mv);
        while (root && node[root].min < 0) {
            static int _si[200], topi, _sj[200], topj, *si, *sj;
            topi = topj = 0, si = _si, sj = _sj;
            int *i = &root, *j = &root;
            while (*i) {
                __pushdown(*i);
                if (node[*i].val < 0) break;
                si[topi ++] = *i;
                int c = node[*i].son[1] && node[node[*i].son[1]].min < 0;
                i = &node[*i].son[c];
            }
            while (*j) {
                __pushdown(*j);
                if (*j == (*i ^ 1)) break;
                sj[topj ++] = *j;
                int c = __cmp(*j, *i ^ 1);
                j = &node[*j].son[c];
            }
            if (node[*i].up > node[*j].up) {
                swap(i, j), swap(si, sj), swap(topi, topj);
            }
            int w = node[*i].val + node[*j].val;
            if (w < 0) {
                ans_sum -= w, ans_id.push_back(*i >> 1);
                *j = __merge(node[*j].son[0], node[*j].son[1]);
                for (; topj --; __update(sj[topj]));
                *i = __merge(node[*i].son[0], node[*i].son[1]);
                for (; topi --; __update(si[topi]));
            } else {
                int w1 = Rand() % (w + 1);
                node[*i].val = w1, node[*j].val = w - w1;
                for (__update(*j); topj --; __update(sj[topj]));
                for (__update(*i); topi --; __update(si[topi]));
            }
        }
    }
} tr[MAX_N];

int main() {
    N = read_int(), Q = read_int(), Ty = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int(), y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    for (int i = 0; i <= N; i ++) lev[i] = -1;
    conq_build(1, N, 0);
    for (int qid = 1; qid <= Q; qid ++) {
        int op = read_int(), x, y, w, u;
        if (op == 1) {
            x = read_int(), y = read_int(), w = read_int();
            if (Ty) {
                x = (x + ans_sum) % N + 1;
                y = (y + ans_sum) % N + 1;
                w = (w + ans_sum) % N + 1;
            }
            P ++, ans_sum += w;
            auto d = dfn[lev[u = get_conq_lca(x, y)]];
            if (d[x][0] > d[y][0]) swap(x, y);
            int w1 = Rand() % (w << 1 | 1);
            tr[u].insert(P << 1 | 0, d[x][0], w1);
            tr[u].insert(P << 1 | 1, d[y][0], w * 2 - w1);
        } else {
            x = read_int(), w = read_int();
            if (Ty) {
                x = (x + ans_sum) % N + 1;
                w = (w + ans_sum) % N + 1;
            }
            ans_sum <<= 1, ans_id.clear();
            for (u = x; u; u = moth[u]) {
                auto d = dfn[lev[u]];
                tr[u].modify(d[u][0], d[u][1], d[x][0], d[x][1], -w * (u == x ? 1 : 2));
            }
            ans_sum >>= 1;
            sort(ans_id.begin(), ans_id.end());
            write_int(ans_sum), write_char(' '), write_int(ans_id.size());
            for (int v: ans_id) write_char(' '), write_int(v);
            write_char('\n');
        }
    }
    write_flush();
    return 0;
}