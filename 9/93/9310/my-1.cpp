#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline i64 read_int() {
    i64 x = 0;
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

const int MAX_N = 250000 + 5;

int N, M, Q;
int ans[MAX_N], col[MAX_N];
int en, elast[MAX_N];
struct Event {
    int t, k, next;
} e[MAX_N << 1];
int qn, qlast[MAX_N];
struct Query {
    int t, next;
    i64 b;
} q[MAX_N];
void add_opt(int t, int l, int r, int c, int k) {
    col[t] = c;
    e[++ en] = (Event) {t, k, elast[l]};
    elast[l] = en;
    e[++ en] = (Event) {t, -k, elast[r + 1]};
    elast[r + 1] = en;
}
void add_query(int t, int a, i64 b) {
    q[++ qn] = (Query) {t, qlast[a], b};
    qlast[a] = qn;
}

#define mid (l + r >> 1)
namespace SEG_1 {
    const int MAX_SEG = 1 << 19 | 5;
    i64 d[MAX_N];
    struct Node {
        i64 lza, lzm;
        inline void modify(i64 a, i64 m) {
            lza = lza + a;
            lzm = max(lzm + a, m);
        }
    } node[MAX_SEG];
    void pushdown(int i) {
        i64 a = node[i].lza, m = node[i].lzm;
        node[i].lza = 0, node[i].lzm = 0;
        node[i << 1].modify(a, m);
        node[i << 1 | 1].modify(a, m);
    }
    void modify(int i, int l, int r, int ml, int mr, int mv) {
        if (ml <= l && r <= mr) return node[i].modify(mv, 0);
        pushdown(i);
        if (ml <= mid) modify(i << 1, l, mid, ml, mr, mv);
        if (mid < mr) modify(i << 1 | 1, mid + 1, r, ml, mr, mv);
    }
    i64 query(int i, int l, int r, int pos) {
        if (l == r) return max(node[i].lza, node[i].lzm);
        i64 res = pos <= mid ? 
        query(i << 1, l, mid, pos) :
        query(i << 1 | 1, mid + 1, r, pos);
        return max(res + node[i].lza, node[i].lzm);
    }
    void modify(int ml, int mr, int mv) {
        modify(1, 1, N, ml, mr, mv);
        if (mv <= 0) return;
        for (int i = ml; i <= N; i += i & -i) d[i] += mv;
        for (int i = mr + 1; i <= N; i += i & -i) d[i] -= mv;
    }
    i64 query(int a, i64 b) {
        i64 now = query(1, 1, N, a), all = 0;
        if (now < b) return 0;
        for (int i = a; i >= 1; i -= i & -i) all += d[i];
        return all - now + b;
    }
}
namespace SEG_2 {
    i64 q_, s[MAX_N];
    void init() {
        for (q_ = 1; q_ << 1 <= Q; q_ <<= 1);
    }
    void modify(int pos, int val) {
        for (int i = pos; i <= Q; i += i & -i) s[i] += val;
    }
    int query(i64 val) {
        int i = 0;
        for (int j = q_; j; j >>= 1) {
            if (i + j <= Q && s[i + j] < val) {
                val -= s[i += j];
            }
        }
        return i + 1;
    }
}
#undef mid

int main() {
    N = read_int(), M = read_int(), Q = read_int();
    for (int i = 1; i <= Q; i ++) {
        int op = read_int();
        if (op == 3) {
            i64 a = read_int(), b = read_int();
            b = SEG_1::query(a, b);
            if (b) add_query(i, a, b);
        } else {
            ans[i] = -1;
            int l = read_int(), r = read_int();
            if (op == 1) {
                int c = read_int(), k = read_int();
                SEG_1::modify(l, r, k);
                add_opt(i, l, r, c, k);
            } else if (op == 2) {
                int k = read_int();
                SEG_1::modify(l, r, -k);
            }
        }
    }
    SEG_2::init();
    for (int p = 1; p <= N; p ++) {
        for (int i = elast[p]; i; i = e[i].next) {
            SEG_2::modify(e[i].t, e[i].k);
        }
        for (int i = qlast[p]; i; i = q[i].next) {
            int t = SEG_2::query(q[i].b);
            ans[q[i].t] = col[t];
        }
    }
    for (int i = 1; i <= Q; i ++) {
        if (ans[i] != -1) printf("%d\n", ans[i]);
    }
    return 0;
}