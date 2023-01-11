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
const int P = 10007;

int N, Q, T, F;
int inv[P], a[MAX_N];

struct Matrix {
    int f[10][10];
    void clear(int val) {
        f[0][0] = f[1][1] = f[2][2] = f[3][3] = f[4][4] =
        f[5][5] = f[6][6] = f[7][7] = f[8][8] = f[9][9] = val;
    }
    void gen(int val) {
        f[0][0] = f[1][2] = f[2][2] = f[3][5] = f[4][5] =
        f[5][5] = f[6][9] = f[7][9] = f[8][9] = f[9][9] = val;
        f[0][1] = f[1][1] = f[2][4] = f[3][4] = f[4][4] =
        f[5][8] = f[6][8] = f[7][8] = f[8][8] = val + 1;
        f[0][3] = f[1][3] = f[3][3] = f[2][7] = f[4][7] = 
        f[6][7] = f[7][7] = val + 2;
        f[0][6] = f[1][6] = f[3][6] = f[6][6] = val + 3;
    }
    void gen_inv(const Matrix &t) {
        static int g[10][20];
        for (int i = 0; i < F; i ++) {
            for (int j = 0; j < F; j ++) {
                g[i][j] = t.f[i][j];
                g[i][F + j] = i == j;
            }
        }
        for (int i = 0, k; i < F; i ++) {
            for (k = i; k < F && !g[k][i]; k ++);
            if (k != i) {
                for (int j = i; j < F << 1; j ++) {
                    swap(g[i][j], g[k][j]);
                }
            }
            if (g[i][i] != 1) {
                int t = inv[g[i][i]];
                for (int j = i; j < F << 1; j ++) {
                    g[i][j] = g[i][j] * t % P;
                }
            }
            for (k = i + 1; k < F; k ++) {
                if (g[k][i]) {
                    int t = P - g[k][i];
                    for (int j = i; j < F << 1; j --) {
                        g[k][j] = (g[k][j] + t * g[i][j]) % P;
                    }
                }
            }
        }
        for (int i = F - 1; i >= 0; i --) {
            for (int k = i - 1; k >= 0; k --) {
                int t = P - g[k][i];
                for (int j = i; j < F << 1; j ++) {
                    g[k][j] = (g[k][j] + t * g[i][j]) % P;
                }
            }
        }
        for (int i = 0; i < F; i ++) {
            for (int j = 0; j < F; j ++) {
                f[i][j] = g[i][j + F];
            }
        }
    }
    void rmuleq(const Matrix &t) {
        static int g[10][10];
        for (int i = 0; i < F; i ++) {
            for (int k = 0; k < F; k ++) {
                for (int j = 0; j < F; j ++) {
                    g[i][j] += f[i][k] * t.f[k][j];
                }
            }
        }
        for (int i = 0; i < F; i ++) {
            for (int j = 0; j < F; j ++) {
                f[i][j] = g[i][j] % P;
                g[i][j] = 0;
            }
        }
    }
    void lmuleq(const Matrix &t) {
        static int g[10][10];
        for (int i = 0; i < F; i ++) {
            for (int k = 0; k < F; k ++) {
                for (int j = 0; j < F; j ++) {
                    g[i][j] += t.f[i][k] * f[k][j];
                }
            }
        }
        for (int i = 0; i < F; i ++) {
            for (int j = 0; j < F; j ++) {
                f[i][j] = g[i][j] % P;
                g[i][j] = 0;
            }
        }
    }
} pfx[MAX_N], ipfx[MAX_N], ans;


int main() {
    N = read_int(), Q = read_int(), T = read_int();
    inv[1] = 1;
    for (int i = 2; i < P; i ++) {
        inv[i] = (P - P / i) * inv[P % i] % P;
    }
    F = T == 1 ? 3 : T == 2 ? 6 : 10;
    pfx[0].clear(1);
    ipfx[0].clear(1);
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        pfx[i].gen(a[i]);
        ipfx[i].gen_inv(pfx[i]);
        pfx[i].lmuleq(pfx[i - 1]);
        ipfx[i].rmuleq(ipfx[i - 1]);
    }
    for (int i = 1; i <= Q; i ++) {
        int l = read_int(), r = read_int();
        ans = ipfx[l - 1], ans.rmuleq(pfx[r]);
        for (int j = r = 0; j < F; j ++) {
            r += ans.f[0][j];
        }
        printf("%d\n", r % P);
    }
    return 0;
}