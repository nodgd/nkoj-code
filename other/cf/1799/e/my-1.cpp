#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 50 + 5;

int T, N, M;
char a[MAX_N][MAX_N];
int lu[MAX_N], ru[MAX_N], ld[MAX_N], rd[MAX_N], fu[MAX_N], fd[MAX_N];


int main() {
    for (scanf("%d", &T); T --; ) {
        scanf("%d%d", &N, &M);
        for (int i = 1; i <= N; i ++) {
            scanf("%s", a[i] + 1);
        }
        for (int i = 1; i <= N; i ++) {
            int l = 1, r = M;
            for (; l <= M && a[i][l] == '.'; l ++);
            for (; r >= 1 && a[i][r] == '.'; r --);
            lu[i] = ld[i] = l;
            ru[i] = rd[i] = r;
            fu[i] = fd[i] = l > r;
        }
        for (int i = 2; i <= N; i ++) {
            lu[i] = min(lu[i], lu[i - 1]);
            ru[i] = max(ru[i], ru[i - 1]);
            fu[i] &= fu[i - 1];
        }
        for (int i = N - 1; i >= 1; i --) {
            ld[i] = min(ld[i], ld[i + 1]);
            rd[i] = max(rd[i], rd[i + 1]);
            fd[i] &= fd[i + 1];
        }
        for (int i = 1; i <= N; i ++) {
            if (fd[i]) break;
            lu[i] = max(lu[i], ld[i]);
            ru[i] = min(ru[i], rd[i]);
            if (i > 1 && !fu[i - 1]) {
                lu[i] = min(lu[i], ru[i - 1]);
                ru[i] = max(ru[i], lu[i - 1]);
            }
            for (int j = lu[i]; j <= ru[i]; j ++) {
                a[i][j] = '#';
            }
        }
        for (int i = 1; i <= N; i ++) {
            printf("%s\n", a[i] + 1);
        }
        printf("\n");
        memset(a, 0, sizeof(a));
    }
    return 0;
}