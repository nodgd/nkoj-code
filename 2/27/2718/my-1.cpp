#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 20 + 5;
const int MAX_2M = 1 << 15 | 5;
const int P = 10086;

int N, M, R;
int C[MAX_N];
int f[MAX_N][MAX_2M];
bool ok[MAX_2M];

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        int y;
        while(scanf("%d", &y) && y) {
            C[i] |= 1 << y - 1;
        }
    }
    R = (1 << M) - 1;
    ok[0] = true;
    for (int S = 1; S <= R; S ++) {
        int t = S & -S;
        ok[S] = (S & t << 1) && ok[S - 3 * t];
    }
    f[0][R] = 1;
    for (int i = 1; i <= N; i ++) {
        int MT1 = R - C[i - 1], T1 = MT1;
        do {
            int T = C[i - 1] | T1;
            if (!f[i - 1][T] || R - T & C[i]) {
                continue;
            }
            int S0 = R - T + C[i], S1 = 0, fit = f[i - 1][T];
            do {
                if (ok[S1]) {
                    int &fis = f[i][S0 | S1];
                    fis += fit;
                    fis -= fis >= P ? P : 0;
                }
            } while (S1 = S1 - 1 & R - S0);
        } while ((T1 = T1 - 1 & MT1) != MT1);
    }
    printf("%d\n", f[N][R]);
    return 0;
}