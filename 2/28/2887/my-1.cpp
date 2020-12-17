#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100 + 5;

int N;
int a[MAX_N][MAX_N], ans;

int main() {
    scanf("%d", &N);
    for (int j = 1; j <= N; j ++) {
        scanf("%d", &a[1][j]);
    }
    for (int i = 2; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            a[i][j] = a[i - 1][j] + N;
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            printf("%d%c", a[i][j], j < N ? ' ' : '\n');
        }
        ans += a[i][i] * a[i][N + 1 - i];
    }
    printf("%d\n", ans);
    return 0;
}