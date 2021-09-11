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
const int MAX_N = 600000 + 5;

int N, M;
int f[MAX_N], w[MAX_N], c[MAX_N];
i64 s[MAX_N], v[MAX_N];
int o, l[MAX_N], r[MAX_N], d[MAX_N], t[MAX_N];

int merge(int i, int j) {
    if (!i || !j) return i + j;
    if (v[i] < v[j]) swap(i, j);
    r[i] = merge(r[i], j);
    if (d[l[i]] < d[r[i]]) swap(l[i], r[i]);
    d[i] = d[r[i]] + 1;
    return i;
}
int main() {
    N = read_int(), M = read_int();
    for (int i = 2; i <= N + M; i ++) {
        c[f[i] = read_int()] ++, s[i] = w[i] = read_int();
    }
    d[0] = -1;
    for (int i = M; i >= 1; i --) {
        l[i << 1] = i << 1 | 1;
        t[i + N] = i << 1;
    }
    for (int i = N + M; i >= 1; i --) {
        s[f[i]] += s[i];
        for (int j = c[i]; i <= N && j > 1; j --) {
            t[i] = merge(l[t[i]], r[t[i]]);
        }
        if (i == 1) break;
        v[t[i]] += w[i];
        v[v[l[t[i]]] >= v[r[t[i]]] ? l[t[i]] : r[t[i]]] += w[i];
        t[f[i]] = merge(t[f[i]], t[i]);
    }
    for (int i = 0; i <= M; i ++) {
        i64 x = v[t[1]];
        t[1] = merge(l[t[1]], r[t[1]]);
        s[1] -= i * (x - v[t[1]]);
    }
    printf("%lld\n", s[1]);
    return 0;
}