#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100 + 5;
const int MAX_V = 300 + 5;

int N, A, B;
int av[MAX_N], aw[MAX_N];
int f[MAX_V][MAX_V];

int main() {
    scanf("%d%d%d", &N, &A, &B);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &av[i]);
    }
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &aw[i]);
    }
    for (int i = 1; i <= N; i ++) {
        for (int x = A; x >= 0; x --) {
            for (int y = B; y >= 0; y --) {
                if (x >= av[i]) {
                    f[x][y] = max(f[x][y], f[x - av[i]][y] + aw[i]);
                }
                if (y >= av[i]) {
                    f[x][y] = max(f[x][y], f[x][y - av[i]] + aw[i]);
                }
            }
        }
    }
    printf("%d\n", f[A][B]);
    return 0;
}