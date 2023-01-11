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
const int MAX_SEG = 1 << 18 | 5;

int N, Q;
struct Item {
    int b, i, ab;
    bool operator < (const Item &t) {
        return b > t.b || b == t.b && i < t.i;
    }
} a[MAX_N];
int pos[MAX_N];
i64 ans;

int f[MAX_N], g[MAX_N];

struct SegmentNode {
    int maxg, lazy;
    pair<int,int> max0, min1;
    void add(int v) {
        maxg += v, lazy += v;
    }
    void modify(int p) {
        max0 = f[p] ? make_pair(0, 0) : make_pair(a[p].ab, p);
        min1 = f[p] ? make_pair(a[p].ab, p) : make_pair(INT_MAX, 0);
    }
} node[MAX_SEG];
#define mid (l + r >> 1)
void segment_update_g(int i) {
    auto &p = node[i], &ls = node[i << 1], &rs = node[i << 1 | 1];
    p.maxg = max(ls.maxg, rs.maxg);
}
void segment_update_01(int i) {
    auto &p = node[i], &ls = node[i << 1], &rs = node[i << 1 | 1];
    p.max0 = max(ls.max0, rs.max0);
    p.min1 = min(ls.min1, rs.min1);
}
void segment_pushdown(int i) {
    auto &ls = node[i << 1], &rs = node[i << 1 | 1];
    int lz = node[i].lazy;
    node[i].lazy = 0;
    ls.maxg += lz, ls.lazy += lz;
    rs.maxg += lz, rs.lazy += lz;
}
void segment_build(int i, int l, int r) {
    if (l == r) {
        node[i].maxg = g[l];
        node[i].modify(l);
    } else {
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        segment_update_g(i);
        segment_update_01(i);
    }
}
int segment_query_left(int i, int l, int r, int p) {
    int t = 0;
    if (node[i].maxg < 0) return 0;
    if (l == r) return l;
    segment_pushdown(i);
    if (mid < p) t = segment_query_left(i << 1 | 1, mid + 1, r, p);
    if (t) return t;
    return segment_query_left(i << 1, l, mid, p);
}
int segment_query_right(int i, int l, int r, int p) {
    int t = N + 1;
    if (node[i].maxg < 0) return N + 1;
    if (l == r) return l;
    segment_pushdown(i);
    if (p <= mid) t = segment_query_right(i << 1, l, mid, p);
    if (t <= N) return t;
    return segment_query_right(i << 1 | 1, mid + 1, r, p);
}
void segment_add(int i, int l, int r, int ml, int mr, int mv) {
    if (ml <= l && r <= mr) return node[i].add(mv);
    segment_pushdown(i);
    if (ml <= mid) segment_add(i << 1, l, mid, ml, mr, mv);
    if (mid < mr) segment_add(i << 1 | 1, mid + 1, r, ml, mr, mv);
    segment_update_g(i);
}
pair<int,int> qres;
void segment_query_max0(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return qres = max(qres, node[i].max0), (void)0;
    if (ql <= mid) segment_query_max0(i << 1, l, mid, ql, qr);
    if (mid < qr) segment_query_max0(i << 1 | 1, mid + 1, r, ql, qr);
}
void segment_query_min1(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return qres = min(qres, node[i].min1), (void)0;
    if (ql <= mid) segment_query_min1(i << 1, l, mid, ql, qr);
    if (mid < qr) segment_query_min1(i << 1 | 1, mid + 1, r, ql, qr);
}
void segment_modify(int i, int l, int r, int mp) {
    if (l == r) return node[i].modify(l);
    if (mp <= mid) segment_modify(i << 1, l, mid, mp);
    if (mid < mp) segment_modify(i << 1 | 1, mid + 1, r, mp);
    segment_update_01(i);
}
#undef mid

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i].ab = read_int();
    }
    for (int i = 1; i <= N; i ++) {
        a[i].b = read_int();
        a[i].i = i;
        a[i].ab += a[i].b;
    }
    N += N & 1;
    sort(a + 1, a + 1 + N);
    for (int i = 1; i <= N; i ++) {
        pos[a[i].i] = i;
    }

    priority_queue<pair<int,int>> pq;
    for (int i = N; i >= 1; i --) {
        ans -= a[i].b;
        pq.push(make_pair(a[i].ab, i));
        if (i & 1) {
            auto tmp = pq.top();
            pq.pop();
            ans += tmp.first;
            f[tmp.second] = 1;
        }
    }
    printf("%lld\n", ans);
    
    for (int i = 1; i <= N; i ++) {
        g[i] = g[i - 1] + f[i] - (i & 1);
    }
    segment_build(1, 1, N);
    Q = read_int();
    for (int i = 1; i <= Q; i ++) {
        int j = read_int(), v = read_int();
        j = pos[j], v += a[j].b;
        if (f[j]) {
            int l = j == 1 ? 0 : segment_query_left(1, 1, N, j - 1);
            qres = make_pair(0, 0);
            segment_query_max0(1, 1, N, l + 1, N);
            int k = qres.second;
            if (k < j) {
                segment_add(1, 1, N, k, j - 1, 1);
            } else {
                segment_add(1, 1, N, j, k - 1, -1);
            }
            ans = ans - a[j].ab + a[k].ab;
            f[j] ^= 1, f[k] ^= 1, a[j].ab = v;
            segment_modify(1, 1, N, j);
            segment_modify(1, 1, N, k);
        } else {
            a[j].ab = v;
            segment_modify(1, 1, N, j);
        }
        if (1) {
            int r = segment_query_right(1, 1, N, j);
            qres = make_pair(INT_MAX, 0);
            segment_query_min1(1, 1, N, 1, r);
            int k = qres.second;
            if (a[j].ab > a[k].ab) {
                if (k < j) {
                    segment_add(1, 1, N, k, j - 1, -1);
                } else {
                    segment_add(1, 1, N, j, k - 1, 1);
                }
                ans = ans - a[k].ab + a[j].ab;
                f[j] ^= 1, f[k] ^= 1;
                segment_modify(1, 1, N, j);
                segment_modify(1, 1, N, k);
            }
        }
        printf("%lld\n", ans);
    }
    return 0;
}