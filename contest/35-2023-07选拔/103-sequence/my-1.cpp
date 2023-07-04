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
inline int read_string(char* s) {
    char* s0 = s;
    for (char ch = read_char(); ch > ' '; ch = read_char()) {
        *s ++ = ch;
    }
    return s - s0;
}

const int MAX_N = 300000 + 5;
const int MAX_B = 4782969;  // = 3 ^ 14
const int S = 243;

int N, M;
char a[MAX_N], b[MAX_B];
int f[MAX_N][3];

int main() {
    // freopen("sequence.in", "r", stdin);
    // freopen("sequence.out", "w", stdout);
    N = read_int(), M = read_int();
    read_string(a + 1);
    for (int i = 1; i <= N; i ++) {
        a[i] -= '0';
    }
    for (int i = 0; i * 3 < MAX_B; i ++) {
        b[i * 3] = b[i];
        b[i * 3 + 1] = b[i] < 2 ? b[i] + 1 : 0;
        b[i * 3 + 2] = b[i] > 0 ? b[i] - 1 : 2;
    }
    for (int i = 1; i <= N; i ++) {
        int &f0 = f[i][0], &f1 = f[i][1];
        for (int j = 0; j < S; j ++) {
            f0 += a[i + j] == b[j];
            f1 += a[i + j] == b[j + S];
        }
        f[i][2] = S - f0 - f1;
    }
    for (int i = 1; i <= M; i ++) {
        int op = read_int();
        if (op == 1) {
            int k = read_int(), u = a[k], v = read_int();
            if (u == v) continue;
            for (int j = 0; j < S && j < k; j ++) {
                f[k - j][0] += (int)(v == b[j]) - (int)(u == b[j]);
                f[k - j][1] += (int)(v == b[j + S]) - (int)(u == b[j + S]);
                f[k - j][2] += (int)(v == b[j + S * 2]) - (int)(u == b[j + S * 2]);
            }
            a[k] = v;
        } else {
            int l = read_int(), r = read_int(), pl = read_int(), pr = pl - l + r;
            int bl = (pl + S - 1) / S, br = pr / S, ans = 0;
            if (bl > br) {
                int k = pl % S + b[br] * S;
                for (; l <= r; l ++, k ++) {
                    ans += a[l] == b[k];
                }
            } else {
                if (pl < bl * S) {
                    int k = pl % S + b[bl - 1] * S, kk = (b[bl - 1] + 1) * S;
                    for (; k < kk; l ++, k ++) {
                        ans += a[l] == b[k];
                    }
                }
                if (pr >= br * S) {
                    int k = pr % S + b[br] * S, kk = b[br] * S;
                    for (; k >= kk; r --, k --) {
                        ans += a[r] == b[k];
                    }
                }
                for (; l < r; l += S, bl ++) {
                    ans += f[l][b[bl]];
                }
            }
            printf("%d\n", ans);
        }
    }
    return 0;
}