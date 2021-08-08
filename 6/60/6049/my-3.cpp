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

const int MAX_N = 400000 + 5;

int N, Q, A;
int a[MAX_N], anext[MAX_N], alast[MAX_N], afar[MAX_N];
int ql[MAX_N], qr[MAX_N], qnext[MAX_N], qlast[MAX_N];
int b[MAX_N], c[MAX_N], qans[MAX_N];

int main() {
    N = read_int();
    A = 0;
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        A = A < a[i] ? a[i] : A;
    }
    for (int i = 1; i <= A; i ++) {
        alast[i] = N + 1;
    }
    for (int i = N; i >= 1; i --) {
        anext[i] = alast[a[i]];
        alast[a[i]] = i;
    }
    for (int i = N; i >= 1; i --) {
        int an = anext[i];
        if (an > N) {
            afar[i] = N + 1;
        } else {
            int ann = anext[an];
            if (ann > N || ann != 2 * an - i) {
                afar[i] = ann;
            } else {
                afar[i] = afar[an];
            }
        }
    }
    Q = read_int();
    for (int i = 1; i <= Q; i ++) {
        ql[i] = read_int();
        qr[i] = read_int();
        qnext[i] = qlast[ql[i]];
        qlast[ql[i]] = i;
    }
    for (int l = N; l >= 1; l --) {
        int an = anext[l];
        for (register int j = l; j <= N; j += j & -j) {
            b[j] ++;
        }
        if (an <= N) {
            for (register int j = an; j <= N; j += j & -j) {
                b[j] --;
            }
            for (register int j = an; j <= N; j += j & -j) {
                c[j] --;
            }
        }
        for (register int j = l; j <= N; j += j & -j) {
            c[j] ++;
        }
        int af = afar[l];
        int anf = afar[an];
        if (af <= N && af != anf) {
            for (register int j = af; j <= N; j += j & -j) {
                c[j] --;
            }
            if (anf <= N) {
                for (register int j = anf; j <= N; j += j & -j) {
                    c[j] ++;
                }
            }
        }
        for (int qj = qlast[l]; qj; qj = qnext[qj]) {
            int r = qr[qj];
            int sb = 0, sc = 0;
            for (register int j = r; j >= 1; j -= j & -j) {
                sb += b[j];
            }
            for (register int j = r; j >= 1; j -= j & -j) {
                sc += c[j];
            }
            qans[qj] = sb + !sc;
        }
    }
    for (int i = 1; i <= Q; i ++) {
        printf("%d\n", qans[i]);
    }
    return 0;
}