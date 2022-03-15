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
const int MAX_N = 50000 + 5;

int N, Q;
int a[MAX_N], qlast[MAX_N];
i64 s[MAX_N], f[MAX_N];
struct Query {
    int l, r, next;
    i64 ans;
} q[MAX_N];

inline int gcd(int a, int b) {
    for (int t; b; t = a, a = b, b = t % a);
    return a;
}
int main() {
    N = read_int(), Q = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        s[i] = s[i - 1] + a[i];
    }
    for (int i = 1; i <= Q; i ++) {
        q[i].l = read_int(), q[i].r = read_int();
        q[i].next = qlast[q[i].r], qlast[q[i].r] = i;
    }
    vector<pair<int,int>> g, gg;
    for (int i = 1; i <= N; i ++) {
        gg.clear();
        for (auto p: g) {
            p.first = gcd(a[i], p.first);
            if (gg.empty() || gg.back().first != p.first) {
                gg.push_back(p);
            }
        }
        if (gg.empty() || gg.back().first != a[i]) {
            gg.push_back(make_pair(a[i], i));
        }
        g.swap(gg);
        for (auto &p: g) {
            i64 val = p.first * (s[i] - s[p.second - 1]);
            for (int j = p.second; j >= 1; j -= j & -j) f[j] = max(f[j], val);
        }
        for (int k = qlast[i]; k; k = q[k].next) {
            i64 &res = q[k].ans;
            for (int j = q[k].l; j <= N; j += j & -j) res = max(res, f[j]);
        }
        qlast[i] = 0;
    }
    for (int i = 1; i <= Q; i ++) {
        q[i].next = qlast[q[i].l], qlast[q[i].l] = i;
    }
    g.clear();
    for (int i = N; i >= 1; i --) {
        gg.clear();
        for (auto p: g) {
            p.first = gcd(a[i], p.first);
            if (gg.empty() || gg.back().first != p.first) {
                gg.push_back(p);
            }
        }
        if (gg.empty() || gg.back().first != a[i]) {
            gg.push_back(make_pair(a[i], i));
        }
        g.swap(gg);
        for (int k = qlast[i]; k; k = q[k].next) {
            i64 &res = q[k].ans;
            for (auto &p: g) {
                res = max(res, p.first * (s[min(q[k].r, p.second)] - s[i - 1]));
            }
        }
    }
    for (int i = 1; i <= Q; i ++) {
        printf("%lld\n", q[i].ans);
    }
    return 0;
}