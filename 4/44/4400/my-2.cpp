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
const int MAX_M = 5000 + 5;
const int Bs = 1000;

int N, M, Q;
i64 a[MAX_N], ss[MAX_M], sl[MAX_M];
vector<int> si[MAX_M], bs;
int sn[MAX_N], sc[MAX_M][MAX_M];

int main() {
    N = read_int();
    M = read_int();
    Q = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    for (int i = 1; i <= M; i ++) {
        sn[i] = read_int();
        if (sn[i] >= Bs) {
            bs.push_back(i);
        }
        si[i].resize(sn[i]);
        for (int j = 0; j < sn[i]; j ++) {
            int k = read_int();
            si[i][j] = k;
            ss[i] += a[k];
        }
        sort(si[i].begin(), si[i].end());
    }
    for (int i = 1; i <= N; i ++) {
        a[i] = 0;
    }
    for (int i: bs) {
        for (int k: si[i]) {
            a[k] = 1;
        }
        for (int j = 1; j <= M; j ++) {
            int c = 0;
            for (int k: si[j]) {
                c += a[k];
            }
            sc[i][j] = c;
        }
        for (int k: si[i]) {
            a[k] = 0;
        }
    }
    while (Q --) {
        char op = read_char();
        while (op != '?' && op != '+') {
            op = read_char();
        }
        if (op == '?') {
            int i = read_int();
            i64 res = ss[i];
            for (int j: bs) {
                res += sl[j] * sc[j][i];
            }
            if (sn[i] < Bs) {
                for (int k: si[i]) {
                    res += a[k];
                }
            }
            printf("%lld\n", res);
        } else {
            int i = read_int();
            int x = read_int();
            if (sn[i] < Bs) {
                for (int k: si[i]) {
                    a[k] += x;
                }
                for (int j: bs) {
                    ss[j] += x * sc[j][i];
                }
            } else {
                sl[i] += x;
            }
        }
    }
    return 0;
}