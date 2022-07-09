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

const int MAX_N = 500000 + 5;
const int MAX_K = 10 + 5;
const int P = 1000000007;

int N, K, W[MAX_K];
int dx[MAX_N][MAX_K], dl[MAX_N][MAX_K], dr[MAX_N][MAX_K];
int p0[MAX_K], p1[MAX_K], ql[MAX_K], qr[MAX_K], qv[MAX_K];
int ans;

int main() {
    N = read_int(), K = read_int();
    ans = 1;
    for (int j = 1; j <= K; j ++) {
        W[j] = read_int();
        ans = 1ll * ans * W[j] % P;
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= K; j ++) {
            dx[i][j] = dx[i - 1][j];
        }
        int c = read_int(), d = read_int();
        dx[i][c] += d;
        for (int j = 1; j <= K; j ++) {
            dl[i][j] = min(dl[i - 1][j], dx[i][j]);
            dr[i][j] = max(dr[i - 1][j], dx[i][j]);
        }
    }
    int bad = 1;
    for (int j = 1; j <= K && ans; j ++) {
        if (dx[N][j] || dr[N][j] - dl[N][j] > W[j] - 1) {
            bad = 0;
        }
    }
    if (bad) {
        printf("-1\n");
        return 0;
    }
    for (int t = 1; t <= K + 2; t ++) {
        int a = 1, c = 1;
        for (int j = 1; j <= K + 2; j ++) {
            if (j != t) {
                a = 1ll * a * (t - j + P) % P;
            }
        }
        for (int b = P - 2; b; b >>= 1) {
            if (b & 1) c = 1ll * c * a % P;
            a = 1ll * a * a % P;
        }
        qv[t] = c;
    }
    for (int i = 1; i <= N; i ++) {
        int t = 1;
        for (int j = 1; j <= K && t; j ++) {
            int l = 1 - dl[i][j];
            int r = W[j] - dr[i][j];
            if (r < l) {
                t = 0;
            } else {
                t = t * (r - l + 1ll) % P;
            }
        }
        if (t) {
            ans += t;
            ans -= ans >= P ? P : 0;
            int tm = 1.1e9;
            for (int j = 1; j <= K; j ++) {
                if (dx[N][j] < 0) {
                    p1[j] = dx[N][j];
                    p0[j] = W[j] - dr[N][j] - max(dx[N][j] - dl[N][j], -dl[i][j]);
                } else {
                    p1[j] = -dx[N][j];
                    p0[j] = W[j] - max(dr[N][j] - dx[N][j], dr[i][j]) + dl[N][j];
                }
                if (p1[j]) {
                    tm = min(tm, (p0[j] - 1) / -p1[j]);
                }
            }
            if (tm <= K + 2) {
                int sum = 0;
                for (int t = 1; t <= tm; t ++) {
                    int cnt = 1;
                    for (int j = 1; j <= K; j ++) {
                        cnt = 1ll * cnt * (p1[j] * t + p0[j]) % P;
                    }
                    sum += cnt;
                    sum -= sum >= P ? P : 0;
                }
                ans += sum;
                ans -= ans >= P ? P : 0;
            } else {
                ql[0] = 1;
                for (int t = 1; t <= K + 2; t ++) {
                    ql[t] = 1ll * ql[t - 1] * (tm - t + P) % P;
                }
                qr[K + 3] = 1;
                for (int t = K + 2; t >= 1; t --) {
                    qr[t] = 1ll * qr[t + 1] * (tm - t + P) % P;
                }

                int res = 0, sum = 0;
                for (int t = 1; t <= K + 2; t ++) {
                    int cnt = 1;
                    for (int j = 1; j <= K; j ++) {
                        cnt = 1ll * cnt * (p1[j] * t + p0[j]) % P;
                    }
                    sum += cnt;
                    sum -= sum >= P ? P : 0;
                    res = (res + 1ll * sum * ql[t - 1] % P * qr[t + 1] % P * qv[t]) % P;
                }
                ans += res;
                ans -= ans >= P ? P : 0;
            }
        }
    }
    printf("%d\n", ans);
    return 0;
}