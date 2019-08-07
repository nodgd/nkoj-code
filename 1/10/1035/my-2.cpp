#include <cstdio>

const int MAX_M = 500 + 5;

int N;
int aM, a[MAX_M];
int bM, b[MAX_M];
int f[MAX_M];

int main() {
    scanf("%d", &N);
    for (int iN = 1; iN <= N; iN ++) {
        scanf("%d", &aM);
        for (int i = 1; i <= aM; i ++) {
            scanf("%d", &a[i]);
        }
        scanf("%d", &bM);
        for (int i = 1; i <= bM; i ++) {
            scanf("%d", &b[i]);
        }
        for (int i = 1; i <= aM; i ++) {
            int fMax = 0;
            for (int j = 1; j <= bM; j ++) {
                if (a[i] > b[j] && fMax < f[j]) {
                    fMax = f[j];
                }
                if (a[i] == b[j] && f[j] < fMax + 1) {
                    f[j] = fMax + 1;
                }
            }
        }
        int ans = 0;
        for (int i = 1; i <= bM; i ++) {
            if (ans < f[i]) {
                ans = f[i];
            }
        }
        printf("%d\n", ans);
        for (int i = 1; i <= aM; i ++) {
            a[i] = 0;
        }
        for (int i = 1; i <= bM; i ++) {
            b[i] = 0;
        }
        for (int i = 1; i <= bM; i ++) {
            f[i] = 0;
        }
    }
    return 0;
}