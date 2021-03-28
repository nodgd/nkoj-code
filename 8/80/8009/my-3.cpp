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
const int MAX_E = 300000 + 5;
const int MAX_TRIE = 1 << 25 | 5;

int N, Q, K, K2;
struct Item {
    int a, b;
} v[MAX_N];
struct Query {
    int l, r, c, d;
} q[MAX_N];
int E, e[MAX_E], e_[MAX_E], ev[MAX_E];
int ans[MAX_N];
int tr[MAX_TRIE];

inline void trie_insert(int a, int b) {
    tr[K2 + (a ^= b)] ++;
    for (register int i = K2 + a; i > 1; i >>= 1, b >>= 1) tr[i ^ 1] += b & 1;
}
inline void trie_insert(int a) {
    for (register int i = K2 + a; i > 1; i >>= 1) tr[i] ++;
}
inline void trie_clear(int a, int b) {
    tr[K2 + (a ^= b)] = 0;
    for (register int i = K2 + a; i > 1; i >>= 1, b >>= 1) tr[i ^ 1] = 0;
}
inline void trie_clear(int a) {
    for (register int i = K2 + a; i > 1; i >>= 1) tr[i] = 0;
}
inline int trie_query(int c) {
    register int res = 0;
    for (register int i = K2 + c; i > 1; i >>= 1) res += tr[i];
    return res;
}
inline int trie_query(int c, int d) {
    register int res = tr[K2 + (c ^= d)];
    for (register int i = K2 + c; i > 1; i >>= 1, d >>= 1) res += tr[i ^ 1] * (d & 1);
    return res;
}

inline bool cmp_by_pos(register int i, register int j) {
    register int ri = i < 0 ? -i : i & 1 ? q[i >> 1].r : q[i >> 1].l - 1;
    register int rj = j < 0 ? -j : j & 1 ? q[j >> 1].r : q[j >> 1].l - 1;
    return ri < rj || ri == rj && i < j;
}
inline bool cmp_by_bd(register int i, register int j) {
    register int bdi = i < 0 ? v[-i].b : q[i >> 1].d;
    register int bdj = j < 0 ? v[-j].b : q[j >> 1].d;
    return bdi < bdj;
}
void conq_solve(int L, int R) {
    if (R - L + 1 <= 150) {
        int cnt_v = ev[R] - ev[L - 1];
        if (0 < cnt_v && cnt_v < R - L + 1) {
            for (int j = L + 1, kj; j <= R; j ++) {
                if ((kj = e[j]) > 0) {
                    register int c = q[kj >> 1].c, d = q[kj >> 1].d, res = 0;
                    for (register int i = L, ki; i < j; i ++) {
                        if ((ki = -e[i]) > 0) {
                            res += (v[ki].a ^ c) <= (v[ki].b < d ? v[ki].b : d);
                        }
                    }
                    ans[kj >> 1] += res * (kj & 1 ? 1 : -1);
                }
            }
        }
        sort(e + L, e + R + 1, cmp_by_bd);
    } else {
        int Mid = L + R >> 1;
        conq_solve(L, Mid);
        conq_solve(Mid + 1, R);
        for (int i = L, j = Mid + 1, k; i <= Mid || j <= R; ) {
            if (i <= Mid && (j > R || cmp_by_bd(e[i], e[j]))) {
                if ((k = e[i ++]) < 0) trie_insert(v[-k].a, v[-k].b);
            } else {
                if ((k = e[j ++]) > 0) ans[k >> 1] += trie_query(q[k >> 1].c) * (k & 1 ? 1 : -1);
            }
        }
        for (int i = L, k; i <= Mid; i ++) {
            if ((k = e[i]) < 0) trie_clear(v[-k].a, v[-k].b);
        }
        for (int i = Mid, j = R, k; i >= L || j > Mid; ) {
            if (i >= L && (j <= Mid || !cmp_by_bd(e[i], e[j]))) {
                if ((k = e[i --]) < 0) trie_insert(v[-k].a);
            } else {
                if ((k = e[j --]) > 0) ans[k >> 1] += trie_query(q[k >> 1].c, q[k >> 1].d) * (k & 1 ? 1 : -1);
            }
        }
        for (int i = Mid, k; i >= L; i --) {
            if ((k = e[i]) < 0) trie_clear(v[-k].a);
        }
        for (int i = L, j = Mid + 1, k = L; i <= Mid || j <= R; ) {
            e_[k ++] = e[(i <= Mid && (j > R || cmp_by_bd(e[i], e[j]))) ? i ++ : j ++];
        }
        for (int i = L; i <= R; i ++) e[i] = e_[i];
    }
}

int main() {
    N = read_int(), Q = read_int();
    for (int i = 1; i <= N; i ++) {
        v[i].a = read_int(), v[i].b = read_int();
        for (; 1 << K <= v[i].a; K ++);
    }
    for (int i = 1, j = 1; i <= Q; i ++) {
        q[i].l = read_int(), q[i].r = read_int();
        q[i].c = read_int(), q[i].d = read_int();
        for (; 1 << K <= q[i].c; K ++);
    }
    K2 = 1 << K;
    for (int i = 1, t = (1 << K) - 1; i <= N; i ++) {
        v[i].b = min(v[i].b, t), e[++ E] = -i;
    }
    for (int i = 1, t = (1 << K) - 1; i <= Q; i ++) {
        q[i].d = min(q[i].d, t);
        e[++ E] = i << 1, e[++ E] = i << 1 | 1;
    }
    sort(e + 1, e + 1 + E, cmp_by_pos);
    for (int i = 1; i <= E; i ++) ev[i] = ev[i - 1] + (e[i] < 0);
    conq_solve(1, E);
    for (int i = 1; i <= Q; i ++) printf("%d\n", ans[i]);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}