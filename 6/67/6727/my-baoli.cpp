#include <bits/stdc++.h>

using namespace std;

const int P = 998244353;
int X, Y, Z, W, N;
int s[65][65][65], ss[65][65][65], v[65][65][65], vv[65][65][65];

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % P;
        a = 1ll * a * a % P;
    }
    return c;
}

int main() {
    scanf("%d%d%d%d", &X, &Y, &Z, &W);
    N = (1ll * X * (X + 1) * Y * (Y + 1) * Z * (Z + 1) >> 3) % P;
    for (int x = 1; x <= X; x ++) {
        for (int y = 1; y <= Y; y ++) {
            for (int z = 1; z <= Z; z ++) {
                scanf("%d", &s[x][y][z]);
                ss[x][y][z] = ss[x - 1][y][z] + ss[x][y - 1][z] + ss[x][y][z - 1]
                            - ss[x - 1][y - 1][z] - ss[x - 1][y][z - 1] - ss[x][y - 1][z - 1]
                            + ss[x - 1][y - 1][z - 1]
                            + !s[x][y][z];
                // printf("ss[%d][%d][%d]=%d\n", x, y, z, ss[x][y][z]);
            }
        }
    }
    for (int x = 1; x <= X; x ++) {
        for (int y = 1; y <= Y; y ++) {
            for (int z = 1; z <= Z; z ++) {
                scanf("%d", &v[x][y][z]);
            }
        }
    }
    int cnt = 0;
    for (int xl = 1; xl <= X; xl ++) {
        for (int xr = xl; xr <= X; xr ++) {
            for (int yl = 1; yl <= Y; yl ++) {
                for (int yr = yl; yr <= Y; yr ++) {
                    for (int zl = 1; zl <= Z; zl ++) {
                        for (int zr = zl; zr <= Z; zr ++) {
                            int t = ss[xr][yr][zr]
                                  - ss[xl - 1][yr][zr] - ss[xr][yl - 1][zr] - ss[xr][yr][zl - 1]
                                  + ss[xl - 1][yl - 1][zr] + ss[xl - 1][yr][zl - 1] + ss[xr][yl - 1][zl - 1]
                                  - ss[xl - 1][yl - 1][zl - 1];
                            if (t == 0) {
                                // printf("x=[%d,%d], y=[%d,%d],z=[%d,%d]\n", xl, xr, yl, yr, zl, zr);
                                cnt ++;
                                vv[xl][yl][zl] ++;
                                vv[xr + 1][yl][zl] --, vv[xl][yr + 1][zl] --, vv[xl][yl][zr + 1] --;
                                vv[xr + 1][yr + 1][zl] ++, vv[xr + 1][yl][zr + 1] ++, vv[xl][yr + 1][zr + 1] ++;
                                vv[xr + 1][yr + 1][zr + 1] --;
                            }
                        }
                    } 
                }
            }
        }
    }
    // printf("cnt=%d\n", cnt);
    int pc = power_mod(cnt, W);
    int ans = 0;
    for (int x = 1; x <= X; x ++) {
        for (int y = 1; y <= Y; y ++) {
            for (int z = 1; z <= Z; z ++) {
                vv[x][y][z] = vv[x - 1][y][z] + vv[x][y - 1][z] + vv[x][y][z - 1]
                            - vv[x - 1][y - 1][z] - vv[x - 1][y][z - 1] - vv[x][y - 1][z - 1]
                            + vv[x - 1][y - 1][z - 1]
                            + vv[x][y][z];
                if (!s[x][y][z]) continue;
                int cv = cnt - vv[x][y][z];
                // printf("x=%d,y=%d,z=%d, vv=%d, cv=%d\n", x, y, z, vv[x][y][z], cv);
                int pv = power_mod(cv, W);
                ans = (ans + 1ll * v[x][y][z] * (pc - pv + P)) % P;
            }
        }
    }
    // printf("ans=%d\n", ans);
    int pn = power_mod(N, W);
    pn = power_mod(pn, P - 2);
    ans = 1ll * ans * pn % P;
    printf("%d\n", ans);
    return 0;
}