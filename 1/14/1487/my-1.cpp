#include <bits/stdc++.h>

using namespace std;

typedef double f64;

const int MAX_N = 18 + 5;
const f64 EPS = 1e-10;

int N;
f64 ax[MAX_N], ay[MAX_N][4];
f64 f[MAX_N][4];

int main() {
    while (scanf("%d", &N) == 1 && N >= 0) {
        ax[0] = 0;
        ay[0][0] = ay[0][1] = ay[0][2] = ay[0][3] = 5;
        ax[N + 1] = 10;
        ay[N + 1][0] = ay[N + 1][1] = ay[N + 1][2] = ay[N + 1][3] = 5;
        for (int i = 1; i <= N; i ++) {
            scanf("%lf%lf%lf%lf%lf", &ax[i], &ay[i][0], &ay[i][1], &ay[i][2], &ay[i][3]);
        }
        for (int i = 1; i <= N + 1; i ++) {
            for (int p = 0; p < 4; p ++) {
                f[i][p] = 1e9;
                for (int j = i - 1; j >= 0; j --) {
                    for (int q = 0; q < 4; q ++) {
                        int ok = 1;
                        for (int k = j + 1; k < i && ok; k ++) {
                            f64 yk = (ay[i][p] * (ax[k] - ax[j]) + ay[j][q] * (ax[i] - ax[k])) / (ax[i] - ax[j]);
                            ok &= ay[k][0] - EPS <= yk && yk <= ay[k][1] + EPS || 
                                  ay[k][2] - EPS <= yk && yk <= ay[k][3] + EPS;
                        }
                        if (ok) {
                            f64 dx = ax[i] - ax[j], dy = ay[i][p] - ay[j][q];
                            f[i][p] = min(f[i][p], f[j][q] + sqrt(dx * dx + dy * dy));
                        }
                    }
                }
            }
        }
        printf("%.2lf\n", f[N + 1][0]);
    }
    return 0;
}