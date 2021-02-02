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

const int P = 998244353;

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}

typedef vector<int> Poly;
void poly_normalization(Poly &a) {
    int t = power_mod(a.back(), P - 2);
    for (int &x: a) x = 1ll * x * t % P;
}
void poly_read(Poly &a) {
    a.resize(read_int() + 1);
    for (int &x: a) x = read_int();
    poly_normalization(a);
}
void poly_write(Poly &a) {
    int na = a.size() - 1;
    for (int i = 0; i <= na; i ++) printf("%d%c", a[i], i < na ? ' ' : '\n');
}
void poly_submod(Poly &a, Poly &b) {
    int na = a.size() - 1, nb = b.size() - 1;
    if (na < nb) return poly_submod(b, a);
    for (int i = nb, j = na; i >= 0; i --, j --) {
        a[j] -= b[i], a[j] += a[j] < 0 ? P : 0;
    }
    for (; a.size() && !a.back(); a.pop_back());
    if (a.size()) poly_normalization(a);
}

int main() {
    Poly a, b;
    poly_read(a);
    poly_read(b);
    for (; a.size() && b.size(); poly_submod(a, b));
    poly_write(a.size() ? a : b);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}