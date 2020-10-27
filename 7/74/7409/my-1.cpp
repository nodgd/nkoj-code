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

const int MAX_N = 1000000 + 5;

int N, Q;
int f[MAX_N], s[MAX_N], d[MAX_N], l[MAX_N], r[MAX_N];
int w[MAX_N], v[MAX_N];


int main() {
    N = read_int();
    Q = read_int();
    for (int i = 2; i <= N; i ++) {
        f[i] = read_int();
        d[i] = d[f[i]] + 1;
        w[i] = read_int();
    }
    for (int i = N; i >= 2; i --) {
        s[f[i]] += s[i] += 1;
    }
    l[1] = r[1] = 1;
    for (int i = 2; i <= N; i ++) {
        l[i] = r[i] = r[f[i]] + 1;
        r[f[i]] += s[i];
    }
    for (int i = 2; i <= N; i ++) {
        w[i] = d[i] & 1 ? w[i] : -w[i];
        v[l[i]] += w[i];
        v[r[i] + 1] -= w[i];
    }
    for (int i = 1; i <= N; i ++) {
        v[i] += v[i - 1];
    }
    for (int i = N; i >= 1; i --) {
        v[i] -= v[i & i - 1];
    }
    for (int i = 1; i <= Q; i ++) {
        int op = read_int();
        if (op == 1) {
            int x = read_int();
            int y = read_int();
            long long b = read_int();
            int p = 0, q = 0;
            for (int j = l[x]; j >= 1; j -= j & -j) {
                p += v[j];
            }
            for (int j = l[y]; j >= 1; j -= j & -j) {
                q += v[j];
            }
            int a = (d[x] & 1 ? -1 : 1) + (d[y] & 1 ? -1 : 1);
            b += (d[x] & 1 ? -p : p);
            b += (d[y] & 1 ? -q : q);
            if (!a && !b) {
                printf("inf\n");
            } else if (!a && b || a && (b & 1)) {
                printf("none\n");
            } else {
                printf("%lld\n", b / a);
            }
        } else {
            int x = read_int();
            int p = read_int();
            p = (d[x] & 1 ? p : -p) - w[x];
            for (int j = l[x]; j <= N; j += j & -j) {
                v[j] += p;
            }
            for (int j = r[x] + 1; j <= N; j += j & -j) {
                v[j] -= p;
            }
            w[x] += p;
        }
    }
    return 0;
}