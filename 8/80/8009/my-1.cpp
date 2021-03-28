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

const int MAX_N = 100000 + 5;
const int MAX_TRIE = 5000000 + 5;

int N, Q, K;
struct Item {
    int a, b;
} v[MAX_N];
struct Query {
    int l, r, c, d;
} q[MAX_N];
int E, e[MAX_N << 2], e_[MAX_N << 2];
int ans[MAX_N];

namespace Trie {
    struct Node {
        int son[2], cnt;
    } node[MAX_TRIE];
    int root = 1, total_node = 1;
    inline int new_node(int &i) {
        return i = i ? i : ++ total_node;
    }
    void insert_ab(int a, int b, int t) {
        int i = root;
        for (int j = K - 1; j >= 0; j --) {
            int x = a >> j & 1;
            int ii = new_node(node[i].son[x]);
            if (b < 1 << j) {
                i = ii;
            } else {
                node[ii].cnt += t;
                b -= 1 << j;
                i = new_node(node[i].son[x ^ 1]);
            }
        }
        node[i].cnt += t;
    }
    void insert_a(int a, int t) {
        int i = root;
        for (int j = K - 1; j >= 0; j --) {
            int x = a >> j & 1;
            i = new_node(node[i].son[x]);
            node[i].cnt += t;
        }
    }
    int query_c(int c) {
        int i = root, res = 0;
        for (int j = K - 1; j >= 0 && i; j --) {
            int x = c >> j & 1;
            i = node[i].son[x];
            res += node[i].cnt;
        }
        return res;
    }
    int query_cd(int c, int d) {
        int i = root, res = 0;
        for (int j = K - 1; j >= 0 && i; j --) {
            int x = c >> j & 1;
            int ii = node[i].son[x];
            if (d < 1 << j) {
                i = ii;
            } else {
                res += node[ii].cnt;
                d -= 1 << j;
                i = node[i].son[x ^ 1];
            }
        }
        res += node[i].cnt;
        return res;
    }
}

inline bool cmp_by_pos(int i, int j) {
    int ri = i < 0 ? -i : i & 1 ? q[i >> 1].r : q[i >> 1].l - 1;
    int rj = j < 0 ? -j : j & 1 ? q[j >> 1].r : q[j >> 1].l - 1;
    return ri < rj || ri == rj && i < j;
}
inline bool cmp_by_bd(int i, int j) {
    int bdi = i < 0 ? v[-i].b : q[i >> 1].d;
    int bdj = j < 0 ? v[-j].b : q[j >> 1].d;
    return bdi < bdj;
}
void conq_solve(int L, int R) {
    if (L == R) return;
    int Mid = L + R >> 1;
    conq_solve(L, Mid);
    conq_solve(Mid + 1, R);
    for (int i = L, j = Mid + 1, k; i <= Mid || j <= R; ) {
        if (i <= Mid && (j > R || cmp_by_bd(e[i], e[j]))) {
            if ((k = e[i ++]) < 0) {
                Trie::insert_ab(v[-k].a, v[-k].b, 1);
            }
        } else {
            if ((k = e[j ++]) > 0) {
                ans[k >> 1] += Trie::query_c(q[k >> 1].c) * (k & 1 ? 1 : -1);
            }
        }
    }
    for (int i = L, k; i <= Mid; i ++) {
        if ((k = e[i]) < 0) {
            Trie::insert_ab(v[-k].a, v[-k].b, -1);
        }
    }
    for (int i = Mid, j = R, k; i >= L || j > Mid; ) {
        if (i >= L && (j <= Mid || !cmp_by_bd(e[i], e[j]))) {
            if ((k = e[i --]) < 0) {
                Trie::insert_a(v[-k].a, 1);
            }
        } else {
            if ((k = e[j --]) > 0) {
                ans[k >> 1] += Trie::query_cd(q[k >> 1].c, q[k >> 1].d) * (k & 1 ? 1 : -1);
            }
        }
    }
    for (int i = Mid, k; i >= L; i --) {
        if ((k = e[i]) < 0) {
            Trie::insert_a(v[-k].a, -1);
        }
    }
    for (int i = L, j = Mid + 1, k = L; i <= Mid || j <= R; ) {
        if (i <= Mid && (j > R || cmp_by_bd(e[i], e[j]))) {
            e_[k ++] = e[i ++];
        } else {
            e_[k ++] = e[j ++];
        }
    }
    for (int i = L; i <= R; i ++) {
        e[i] = e_[i];
    }
}

int main() {
    N = read_int(), Q = read_int();
    for (int i = 1; i <= N; i ++) {
        v[i].a = read_int(), v[i].b = read_int();
        for (; 1 << K <= v[i].a; K ++);
        e[++ E] = -i;
    }
    for (int i = 1, j = 1; i <= Q; i ++) {
        q[i].l = read_int(), q[i].r = read_int();
        q[i].c = read_int(), q[i].d = read_int();
        for (; 1 << K <= q[i].c; K ++);
        e[++ E] = i << 1, e[++ E] = i << 1 | 1;
    }
    for (int i = 1, t = (1 << K) - 1; i <= N; i ++) {
        v[i].b = min(v[i].b, t);
    }
    for (int i = 1, t = (1 << K) - 1; i <= Q; i ++) {
        q[i].d = min(q[i].d, t);
    }
    sort(e + 1, e + 1 + E, cmp_by_pos);
    conq_solve(1, E);
    for (int i = 1; i <= Q; i ++) {
        printf("%d\n", ans[i]);
    }
    fprintf(stderr, "clock=%d, total_node=%d\n", clock(), Trie::total_node);
    return 0;
}