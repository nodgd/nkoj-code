#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 3000 + 5;

int row[MAX_N], col[MAX_N];
char a[MAX_N][MAX_N];

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("datax.in", "w", stdout);
    int N = 3000;
    int M = 3000;
    for (int i = 1; i <= N; i ++) {
        row[i] = rand() % 3;
    }
    for (int j = 1; j <= M; j ++) {
        col[j] = rand() % 3;
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            a[i][j] = '.';
        }
    }
    for (int i = 1; i <= N * sqrt(M); i ++) {
        int x = rand() % N + 1;
        int y = rand() % M + 1;
        if (a[x][y] == '.' && row[x] && col[y]) {
            a[x][y] = '#';
            row[x] -= row[x] == 1;
            col[y] -= col[y] == 1;
        }
    }
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        printf("%s\n", a[i] + 1);
    }
    return 0;
}