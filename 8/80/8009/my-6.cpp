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
const int MAX_TRIE = 1 << 25 | 5;
const int K = 24, K2 = 1 << 24;

int N, Q;
struct Item {
    int a, b, k;
} v[MAX_N], v_[MAX_N];
struct Query {
    int r, c, d, k;
} q[MAX_N << 1], q_[MAX_N << 1];
int ans[MAX_N];
int tr[MAX_TRIE];

inline bool cmp_by_b(const Item &i, const Item &j) {
    return i.b < j.b;
}
inline bool cmp_by_d(const Query &i, const Query &j) {
    return i.d < j.d;
}
inline bool cmp_by_k(const Item &i, const Item &j) {
    return i.k < j.k;
}
inline bool cmp_by_r(const Query &i, const Query &j) {
    return i.r < j.r;
}
inline int binary_search_vb(int l, int r, int b) {
    if (v[l].b > b) return l - 1;
    for (int m; l < r; v[m = l + r + 1 >> 1].b <= b ? l = m : r = m - 1);
    return l;
}
inline int binary_search_qd(int l, int r, int d) {
    if (q[l].d > d) return l - 1;
    for (int m; l < r; q[m = l + r + 1 >> 1].d <= d ? l = m : r = m - 1);
    return l;
}
template<typename Ty> void quick_sort(Ty a[], int l, int r, bool(*cmp)(const Ty &, const Ty &)) {
    if (l >= r) return;
    int i = l, j = r;
    Ty m = a[l + r >> 1], t;
    for (; i <= j; ) {
        for (; cmp(a[i], m); i ++);
        for (; cmp(m, a[j]); j --);
        if (i <= j) t = a[i], a[i] = a[j], a[j] = t, i ++, j --;
    }
    if (l < j) quick_sort(a, l, j, cmp);
    if (i < r) quick_sort(a, i, r, cmp);
}

inline void trie_insert(register int a, register int b) {
    a = K2 + (a ^ b), tr[a] ++;
    tr[a >>  0 ^ 1] += b >>  0 & 1;
    tr[a >>  1 ^ 1] += b >>  1 & 1;
    tr[a >>  2 ^ 1] += b >>  2 & 1;
    tr[a >>  3 ^ 1] += b >>  3 & 1;
    tr[a >>  4 ^ 1] += b >>  4 & 1;
    tr[a >>  5 ^ 1] += b >>  5 & 1;
    tr[a >>  6 ^ 1] += b >>  6 & 1;
    tr[a >>  7 ^ 1] += b >>  7 & 1;
    tr[a >>  8 ^ 1] += b >>  8 & 1;
    tr[a >>  9 ^ 1] += b >>  9 & 1;
    tr[a >> 10 ^ 1] += b >> 10 & 1;
    tr[a >> 11 ^ 1] += b >> 11 & 1;
    tr[a >> 12 ^ 1] += b >> 12 & 1;
    tr[a >> 13 ^ 1] += b >> 13 & 1;
    tr[a >> 14 ^ 1] += b >> 14 & 1;
    tr[a >> 15 ^ 1] += b >> 15 & 1;
    tr[a >> 16 ^ 1] += b >> 16 & 1;
    tr[a >> 17 ^ 1] += b >> 17 & 1;
    tr[a >> 18 ^ 1] += b >> 18 & 1;
    tr[a >> 19 ^ 1] += b >> 19 & 1;
    tr[a >> 20 ^ 1] += b >> 20 & 1;
    tr[a >> 21 ^ 1] += b >> 21 & 1;
    tr[a >> 22 ^ 1] += b >> 22 & 1;
    tr[a >> 23 ^ 1] += b >> 23 & 1;
}
inline void trie_insert(register int a) {
    a = K2 + a;
    tr[a >>  0] ++;
    tr[a >>  1] ++;
    tr[a >>  2] ++;
    tr[a >>  3] ++;
    tr[a >>  4] ++;
    tr[a >>  5] ++;
    tr[a >>  6] ++;
    tr[a >>  7] ++;
    tr[a >>  8] ++;
    tr[a >>  9] ++;
    tr[a >> 10] ++;
    tr[a >> 11] ++;
    tr[a >> 12] ++;
    tr[a >> 13] ++;
    tr[a >> 14] ++;
    tr[a >> 15] ++;
    tr[a >> 16] ++;
    tr[a >> 17] ++;
    tr[a >> 18] ++;
    tr[a >> 19] ++;
    tr[a >> 20] ++;
    tr[a >> 21] ++;
    tr[a >> 22] ++;
    tr[a >> 23] ++;
}
inline void trie_clear(register int a, register int b) {
    a = K2 + (a ^ b), tr[a] = 0;
    tr[a >>  0 ^ 1] = 0;
    tr[a >>  1 ^ 1] = 0;
    tr[a >>  2 ^ 1] = 0;
    tr[a >>  3 ^ 1] = 0;
    tr[a >>  4 ^ 1] = 0;
    tr[a >>  5 ^ 1] = 0;
    tr[a >>  6 ^ 1] = 0;
    tr[a >>  7 ^ 1] = 0;
    tr[a >>  8 ^ 1] = 0;
    tr[a >>  9 ^ 1] = 0;
    tr[a >> 10 ^ 1] = 0;
    tr[a >> 11 ^ 1] = 0;
    tr[a >> 12 ^ 1] = 0;
    tr[a >> 13 ^ 1] = 0;
    tr[a >> 14 ^ 1] = 0;
    tr[a >> 15 ^ 1] = 0;
    tr[a >> 16 ^ 1] = 0;
    tr[a >> 17 ^ 1] = 0;
    tr[a >> 18 ^ 1] = 0;
    tr[a >> 19 ^ 1] = 0;
    tr[a >> 20 ^ 1] = 0;
    tr[a >> 21 ^ 1] = 0;
    tr[a >> 22 ^ 1] = 0;
    tr[a >> 23 ^ 1] = 0;
}
inline void trie_clear(register int a) {
    a = K2 + a;
    tr[a >>  0] = 0;
    tr[a >>  1] = 0;
    tr[a >>  2] = 0;
    tr[a >>  3] = 0;
    tr[a >>  4] = 0;
    tr[a >>  5] = 0;
    tr[a >>  6] = 0;
    tr[a >>  7] = 0;
    tr[a >>  8] = 0;
    tr[a >>  9] = 0;
    tr[a >> 10] = 0;
    tr[a >> 11] = 0;
    tr[a >> 12] = 0;
    tr[a >> 13] = 0;
    tr[a >> 14] = 0;
    tr[a >> 15] = 0;
    tr[a >> 16] = 0;
    tr[a >> 17] = 0;
    tr[a >> 18] = 0;
    tr[a >> 19] = 0;
    tr[a >> 20] = 0;
    tr[a >> 21] = 0;
    tr[a >> 22] = 0;
    tr[a >> 23] = 0;
}
inline int trie_query(register int c) {
    c = K2 + c;
    return 
    tr[c >>  0] +
    tr[c >>  1] +
    tr[c >>  2] +
    tr[c >>  3] +
    tr[c >>  4] +
    tr[c >>  5] +
    tr[c >>  6] +
    tr[c >>  7] +
    tr[c >>  8] +
    tr[c >>  9] +
    tr[c >> 10] +
    tr[c >> 11] +
    tr[c >> 12] +
    tr[c >> 13] +
    tr[c >> 14] +
    tr[c >> 15] +
    tr[c >> 16] +
    tr[c >> 17] +
    tr[c >> 18] +
    tr[c >> 19] +
    tr[c >> 20] +
    tr[c >> 21] +
    tr[c >> 22] +
    tr[c >> 23];
}
inline int trie_query(register int c, register int d) {
    c = K2 + (c ^ d);
    return tr[c] +
    tr[c >>  0 ^ 1] * (d >>  0 & 1) +
    tr[c >>  1 ^ 1] * (d >>  1 & 1) +
    tr[c >>  2 ^ 1] * (d >>  2 & 1) +
    tr[c >>  3 ^ 1] * (d >>  3 & 1) +
    tr[c >>  4 ^ 1] * (d >>  4 & 1) +
    tr[c >>  5 ^ 1] * (d >>  5 & 1) +
    tr[c >>  6 ^ 1] * (d >>  6 & 1) +
    tr[c >>  7 ^ 1] * (d >>  7 & 1) +
    tr[c >>  8 ^ 1] * (d >>  8 & 1) +
    tr[c >>  9 ^ 1] * (d >>  9 & 1) +
    tr[c >> 10 ^ 1] * (d >> 10 & 1) +
    tr[c >> 11 ^ 1] * (d >> 11 & 1) +
    tr[c >> 12 ^ 1] * (d >> 12 & 1) +
    tr[c >> 13 ^ 1] * (d >> 13 & 1) +
    tr[c >> 14 ^ 1] * (d >> 14 & 1) +
    tr[c >> 15 ^ 1] * (d >> 15 & 1) +
    tr[c >> 16 ^ 1] * (d >> 16 & 1) +
    tr[c >> 17 ^ 1] * (d >> 17 & 1) +
    tr[c >> 18 ^ 1] * (d >> 18 & 1) +
    tr[c >> 19 ^ 1] * (d >> 19 & 1) +
    tr[c >> 20 ^ 1] * (d >> 20 & 1) +
    tr[c >> 21 ^ 1] * (d >> 21 & 1) +
    tr[c >> 22 ^ 1] * (d >> 22 & 1) +
    tr[c >> 23 ^ 1] * (d >> 23 & 1);
}

void solve(int vl, int vr, int ql, int qr, int bl, int br) {
    int bm = bl + br >> 1, i, j;
    if (vl > vr || ql > qr || bl == br) {
        quick_sort(v, vl, vr, cmp_by_k);
        quick_sort(q, ql, qr, cmp_by_r);
        if (vr - vl + 1 <= 30 || qr - ql + 1 <= 30) {
            for (j = ql; j <= qr; j ++) {
                register int r = q[j].r, c = q[j].c, d = q[j].d, res = 0, ii;
                for (i = vl; i <= vr && v[i].k <= r; i ++) {
                    res += (v[i].a ^ c) < (v[i].b < d ? v[i].b : d);
                }
                ans[q[j].k >> 1] += res * (q[j].k & 1 ? 1 : -1);
            }
        } else if (vl <= vr && ql <= qr) {
            for (i = vl, j = ql; j <= qr; j ++) {
                for (; i <= vr && v[i].k <= q[j].r; i ++) trie_insert(v[i].a, v[i].b);
                ans[q[j].k >> 1] += trie_query(q[j].c) * (q[j].k & 1 ? 1 : -1);
            }
            for (; -- i >= vl; ) trie_clear(v[i].a, v[i].b);
        }
    } else {
        int vm = binary_search_vb(vl, vr, bm);
        int qm = binary_search_qd(ql, qr, bm);
        solve(vl, vm, ql, qm, bl, bm);
        solve(vm + 1, vr, qm + 1, qr, bm + 1, br);
        if (vl <= vm && qm + 1 <= qr) {
            for (i = vl, j = qm + 1; j <= qr; j ++) {
                for (; i <= vm && v[i].k <= q[j].r; i ++) trie_insert(v[i].a, v[i].b);
                ans[q[j].k >> 1] += trie_query(q[j].c) * (q[j].k & 1 ? 1 : -1);
            }
            for (; -- i >= vl; ) trie_clear(v[i].a, v[i].b);
        }
        if (vm + 1 <= vr && ql <= qm) {
            for (i = vm + 1, j = ql; j <= qm; j ++) {
                for (; i <= vr && v[i].k <= q[j].r; i ++) trie_insert(v[i].a);
                ans[q[j].k >> 1] += trie_query(q[j].c, q[j].d) * (q[j].k & 1 ? 1 : -1);
            }
            for (; -- i >= vm + 1; ) trie_clear(v[i].a);
        }
        for (int i = vl, j = vm + 1, k = vl; i <= vm || j <= vr; ) {
            v_[k ++] = v[i <= vm && (j > vr || v[i].k < v[j].k) ? i ++ : j ++];
        }
        for (int i = vl; i <= vr; i ++) v[i] = v_[i];
        for (int i = ql, j = qm + 1, k = ql; i <= qm || j <= qr; ) {
            q_[k ++] = q[i <= qm && (j > qr || q[i].r <= q[j].r) ? i ++ : j ++];
        }
        for (int i = ql; i <= qr; i ++) q[i] = q_[i];
    }
}
int main() {
    N = read_int(), Q = read_int();
    for (int i = 1; i <= N; i ++) {
        int a = read_int(), b = read_int();
        v[i] = (Item) {a, b, i};
    }
    for (int i = 1; i <= Q; i ++) {
        int l = read_int(), r = read_int();
        int c = read_int(), d = read_int();
        q[i << 1] = (Query) {l - 1, c, d, i << 1};
        q[i << 1 | 1] = (Query) {r, c, d, i << 1 | 1};
    }
    for (int i = 1; i <= N; i ++) v[i].b = min(v[i].b, K2 - 1);
    for (int i = 2; i <= Q + Q + 1; i ++) q[i].d = min(q[i].d, K2 - 1);
    quick_sort(v, 1, N, cmp_by_b);
    quick_sort(q, 2, Q + Q + 1, cmp_by_d);
    solve(1, N, 2, Q + Q + 1, 0, K2 - 1);
    for (int i = 1; i <= Q; i ++) printf("%d\n", ans[i]);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}