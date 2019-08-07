#include <cstdio>

const int MAX_N = 100 + 5;
const int MAX_S = 1000 + 5;

int N, S;
int h[MAX_N];
char f[MAX_S][MAX_S];

int main() {
    scanf("%d", &N);
    for (int i = 1 ;i <= N; i ++) {
        scanf("%d", &h[i]);
    }
    S = 0;
    for (int i = 1; i <= N; i ++) {
        S += h[i];
    }
    S >>= 1;
    f[0][0] = 1;
    for (int i = 1; i <= N; i ++) {
        int hi = h[i];
        for (int j1 = S; j1 >= 0; j1 --) {
            for (int j2 = S; j2 >= 0; j2 --) {
                if (j1 >= hi) {
                    f[j1][j2] |= f[j1 - hi][j2];
                }
                if (j2 >= hi) {
                    f[j1][j2] |= f[j1][j2 - hi];
                }
            }
        }
    }
    while (f[S][S] == 0) {
        S --;
    }
    if (S != 0) {
        printf("%d\n", S);
    } else {
        printf("Impossible\n");
    }
    return 0;
}