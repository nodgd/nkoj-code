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
const int P = 998244353;

int X, Y, Z, W;
char col[65][65][65], co[65][65];
int h[65], p[65];
int f0[65][65], f1[65][65], f2[65][65], f3[65][65];
i64 G, g[65][65][65];

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % P;
        a = 1ll * a * a % P;
    }
    return c;
}

int main() {
    X = read_int(), Y = read_int(), Z = read_int(), W = read_int();
    for (int x = 1; x <= X; x ++) {
        for (int y = 1; y <= Y; y ++) {
            auto col_x_y = col[x][y];
            for (int z = 1; z <= Z; z ++) {
                col_x_y[z] = read_int();
            }
        }
    }
    h[0] = h[Z + 1] = -1;
    for (int xl = 1; xl <= X; xl ++) {
        for (int y = 1; y <= Y; y ++) {
            for (int z = 1; z <= Z; z ++) {
                co[y][z] = 1;
            }
        }
        for (int xr = xl; xr <= X; xr ++) {
            for (int z = 1; z <= Z; z ++) {
                h[z] = 0;
            }
            for (int y = 1; y <= Y; y ++) {
                auto col_xr_y = col[xr][y], co_y = co[y];
                for (int z = 1; z <= Z; z ++) {
                    co_y[z] &= col_xr_y[z];
                    h[z] = co_y[z] ? h[z] + 1 : 0;
                }
                auto f0_y = f0[y], f0_y1 = f0[y - 1];
                for (int z = 1; z <= Z; z ++) {
                    int &pz = p[z] = z - 1;
                    for (; h[z] <= h[pz]; pz = p[pz]);
                    f0_y[z] = f0_y[pz] + h[z] * (z - pz);
                }
                for (int z = 1; z <= Z; z ++) {
                    f0_y[z] += f0_y1[z] + f0_y[z - 1] - f0_y1[z - 1];
                }
                auto f1_y = f1[y], f1_y1 = f1[y - 1];
                for (int z = Z; z >= 1; z --) {
                    int &pz = p[z] = z + 1;
                    for (; h[z] <= h[pz]; pz = p[pz]);
                    f1_y[z] = f1_y[pz] + h[z] * (pz - z);
                }
                for (int z = Z; z >= 1; z --) {
                    f1_y[z] += f1_y1[z] + f1_y[z + 1] - f1_y1[z + 1];
                }
            }
            for (int z = 1; z <= Z; z ++) {
                h[z] = 0;
            }
            for (int y = Y; y >= 1; y --) {
                auto co_y = co[y];
                for (int z = 1; z <= Z; z ++) {
                    h[z] = co_y[z] ? h[z] + 1 : 0;
                }
                auto f2_y = f2[y], f2_y1 = f2[y + 1];
                for (int z = 1; z <= Z; z ++) {
                    int &pz = p[z] = z - 1;
                    for (; h[z] <= h[pz]; pz = p[pz]);
                    f2_y[z] = f2_y[pz] + h[z] * (z - pz);
                }
                for (int z = 1; z <= Z; z ++) {
                    f2_y[z] += f2_y[z - 1] + f2_y1[z] - f2_y1[z - 1];
                }
                auto f3_y = f3[y], f3_y1 = f3[y + 1];
                for (int z = Z; z >= 1; z --) {
                    int &pz = p[z] = z + 1;
                    for (; h[z] <= h[pz]; pz = p[pz]);
                    f3_y[z] = f3_y[pz] + h[z] * (pz - z);
                }
                for (int z = Z; z >= 1; z --) {
                    f3_y[z] += f3_y[z + 1] + f3_y1[z] - f3_y1[z + 1];
                }
            }
            int F = f0[Y][Z];
            G += F;
            for (int y = 1; y <= Y; y ++) {
                auto gl_y = g[xl][y], gr_y = g[xr + 1][y];
                for (int z = 1; z <= Z; z ++) {
                    int t = f0[y - 1][Z] + f0[Y][z - 1] + f3[y + 1][1] + f3[1][z + 1];
                    t -= f0[y - 1][z - 1] + f1[y - 1][z + 1] + f2[y + 1][z - 1] + f3[y + 1][z + 1];
                    t = F - t;
                    gl_y[z] += t, gr_y[z] -= t;
                }
            }
        }
    }
    int gw = power_mod(G % P, W), ans = 0;
    for (int x = 1; x <= X; x ++) {
        for (int y = 1; y <= Y; y ++) {
            auto g_x_y = g[x][y], g_x1_y = g[x - 1][y];
            for (int z = 1; z <= Z; z ++) {
                g_x_y[z] += g_x1_y[z];
                int t = (G - g_x_y[z]) % P;
                t = power_mod(t, W);
                int val = read_int();
                ans = (ans + 1ll * val * (gw - t + P)) % P;
            }
        }
    }
    int n = (1ll * X * (X + 1) * Y * (Y + 1) * Z * (Z + 1) >> 3) % P;
    n = power_mod(n, P - 1 - W % P);
    ans = 1ll * ans * n % P;
    printf("%d\n", ans);
    return 0;
}