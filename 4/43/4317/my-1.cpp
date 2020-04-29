#include <bits/stdc++.h>

using namespace std;

typedef unsigned int u32;

const u32 P = 1000000007;

int R, G, B;
u32 f[55][55][55][3][3];

int main() {
    scanf("%d%d%d", &R, &G, &B);
    f[1][0][0][0][0] = R > 0;
    f[0][1][0][1][1] = G > 0;
    f[0][0][1][2][2] = B > 0;
    for (int i = 0; i <= R; i ++) {
        for (int j = 0; j <= G; j ++) {
            for (int k = 0; k <= B; k ++) {
                if (i + j + k >= 2) {
                    int x[3] = {i, j, k};
                    for (int p = 0; p < 3; p ++) {
                        for (int q = 0; q < 3; q ++) {
                            for (int r = 0; r < 3; r ++) {
                                if (q != r && x[p] && x[q] && x[r]) {
                                    // printf("i=%d,j=%d,k=%d, p=%d,q=%d,r=%d, f=%d\n", 
                                    //     i, j, k, p, q, r,
                                    //     f[i - (q == 0)][j - (q == 1)][k - (q == 2)][p][r]
                                    // );
                                    f[i][j][k][p][q] += f[i - (q == 0)][j - (q == 1)][k - (q == 2)][p][r];
                                }
                            }
                            f[i][j][k][p][q] %= P;
                        }
                    }
                }
            }
        }
    }
    u32 ans = 0;
    for (int p = 0; p < 3; p ++) {
        for (int q = 0; q < 3; q ++) {
            if (p != q) {
                ans += f[R][G][B][p][q];
            }
        }
        ans %= P;
    }
    printf("%u\n", ans);
    return 0;
}