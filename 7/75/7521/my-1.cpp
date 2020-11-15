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

int N, M;
int a[MAX_N], ai[MAX_N];
int ql[MAX_N], qr[MAX_N];
i64 s[MAX_N], qans[MAX_N];
int hn, h[MAX_N];

void heap_shift_down(int i) {
    int j = i << 1, t = h[i];
    while (j <= hn) {
        j += j < hn && qans[h[j + 1]] < qans[h[j]];
        if (qans[h[j]] < qans[t]) {
            h[i] = h[j];
            i = j, j = i << 1;
        } else {
            break;
        }
    }
    h[i] = t;
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        ai[i] = i;
    }
    sort(ai + 1, ai + 1 + N, [&] (int i, int j) { 
        return a[i] < a[j];
    });
    for (int i = 1; i <= M; i ++) {
        ql[i] = read_int();
        qr[i] = read_int();
        qans[i] = 1;
        h[i] = i;
    }
    hn = M;
    for (int i = 1; hn; ) {
        int k = h[1];
        for (int t; i <= N && (t = a[ai[i]]) <= qans[k]; i ++) {
            for (int j = ai[i]; j <= N; j += j & -j) {
                s[j] += t;
            }
        }
        i64 res = 1;
        for (int j = qr[k]; j >= 1; j -= j & -j) {
            res += s[j];
        }
        for (int j = ql[k] - 1; j >= 1; j -= j & -j) {
            res -= s[j];
        }
        if (qans[k] == res) h[1] = h[hn --];
        qans[k] = res;
        heap_shift_down(1);
    }
    for (int i = 1; i <= M; i ++) {
        printf("%lld\n", qans[i]);
    }
    return 0;
}