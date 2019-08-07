#include <cstdio>

const int MAX_M = 100 + 5;
const int INF = 999999999;

int M, K;
int a[MAX_M];
int f[MAX_M][MAX_M];
int pl[MAX_M], pr[MAX_M];

int getMax(int num1, int num2) {
    return num1 < num2 ? num2 : num1;
}

int main () {
    scanf("%d%d", &M, &K);
    for (int i = 1; i <= M; i ++) {
        scanf("%d", &a[i]);
    }
    for (int i = 1; i <= M; i ++) {
        f[i][0] = INF;
        for (int j = 1; j <= K && j <= i; j ++) {
            f[i][j] = f[i][j - 1];
            int sa = 0;
            for (int ii = i - 1; ii >= 0; ii --) {
                sa += a[ii + 1];
                int tmp = getMax(f[ii][j - 1], sa);
                if (f[i][j] > tmp) {
                    f[i][j] = tmp;
                }
            }
        }
    }
    for (int j = K, i = M; j >= 1; j --) {
        pr[j] = i;
        for (int sa = 0; i >= 1 && sa + a[i] <= f[M][K]; i --) {
            sa += a[i];
        }
        pl[j] = i + 1;
    }
    for (int i = 1; i <= K; i ++) {
        printf("%d %d\n", pl[i], pr[i]);
    }
    return 0;
}