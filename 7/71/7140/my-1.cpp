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

const int MAX_N = 100000 + 5;
const int Bs = 211;

int N, M;
int ax[MAX_N], ay[MAX_N], at[MAX_N];
int sc[Bs + 5][Bs + 5], bc[MAX_N], cnt;

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        ax[i] = read_int();
        ay[i] = read_int();
    }
    for (int i = 1; i <= M; i ++) {
        if (1) {
            int op = read_int() == 1 ? 1 : -1;
            int k = read_int();
            int t = ax[k] + ay[k];
            int t0 = op == 1 ? i : at[k];
            at[k] ^= t0;
            if (t <= Bs) {
                int *sct = sc[t];
                for (int j = (t0 + ax[k]) % t, je = t0 % t; j != je; j ++, j -= j < t ? 0 : t) {
                    sct[j] += op;
                }
            } else {
                int t1 = t0 + ax[k];
                for (t0 += t; t1 <= M; t0 += t, t1 += t) {
                    bc[t1] += op;
                    t0 <= M ? bc[t0] -= op : 0;
                }
            }
        }
        if (1) {
            int ans = cnt += bc[i];
            for (int t = 1; t <= Bs; t ++) {
                ans += sc[t][i % t];
            }
            printf("%d\n", ans);
        }
    }
    return 0;
}