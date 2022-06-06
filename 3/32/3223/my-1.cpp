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


int N, Q0, Q;
int am[MAX_N], ar[MAX_N], ai[MAX_N];
bool cmp_by_div(int i, int j) {
    return 1ll * am[i] * ar[j] < 1ll * am[j] * ar[i];
}
struct Node {
    int l, r, s, t;
    Node() {}
    Node(int l_, int r_, int s_, int t_) : l(l_), r(r_), s(s_), t(t_) {}
    bool operator < (const Node &p) const {
        return r < p.r;
    }
};
bool cmp_by_t(const Node &a, const Node &b) {
    return a.t < b.t;
}
set<Node> S;
void split(int x) {
    Node p = *S.lower_bound(Node(0, x, 0, 0));
    if (p.l == x) return;
    S.erase(p);
    S.insert(Node(p.l, x - 1, p.s, p.t));
    S.insert(Node(x, p.r, p.s, p.t));
}

Node q[MAX_N << 2];
i64 sr[MAX_N], sm[MAX_N], ans[MAX_N];

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        S.insert(Node(i, i, read_int(), 0));
        am[i] = read_int(), ar[i] = read_int();
        ai[i] = i;
    }
    Q0 = read_int();
    for (int i = 1; i <= Q0; i ++) {
        int t = read_int(), l = read_int(), r = read_int();
        split(l), split(r + 1);
        for (int x = l; x <= r; ) {
            Node p = *S.lower_bound(Node(0, x, 0, 0));
            S.erase(p), x = p.r + 1;
            if (p.s) {
                ans[i] += min(p.s + 1ll * (t - p.t) * ar[p.l], 1ll * am[p.l]);
            } else {
                q[++ Q] = Node(p.l, p.r, i, t - p.t);
            }
        }
        S.insert(Node(l, r, 0, t));
    }
    sort(q + 1, q + 1 + Q, cmp_by_t);
    sort(ai + 1, ai + 1 + N, cmp_by_div);
    for (int i = 1; i <= N; i ++) {
        for (int j = i; j <= N; j += j & -j) {
            sr[j] += ar[i];
        }
    }
    for (int k = 1, i = 1; k <= Q; k ++) {
        for (int t = q[k].t; i <= N; i ++) {
            int r = ar[ai[i]], m = am[ai[i]];
            if (m > 1ll * r * t) break;
            for (int j = ai[i]; j <= N; j += j & -j) {
                sr[j] -= r, sm[j] += m;
            }
        }
        if (1) {
            i64 r = 0, m = 0;
            for (int j = q[k].r; j >= 1; j -= j & -j) {
                r += sr[j], m += sm[j];
            }
            for (int j = q[k].l - 1; j >= 1; j -= j & -j) {
                r -= sr[j], m -= sm[j];
            }
            ans[q[k].s] += r * q[k].t + m;
        }
    }
    for (int i = 1; i <= Q0; i ++) {
        printf("%lld\n", ans[i]);
    }
    return 0;
}