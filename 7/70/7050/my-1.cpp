#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 10 + 5;

int N, ans;
char a[15][15], b[15][15];

void opt(char c[15][15], int x, int y) {
    c[x][y] ^= 1;
    if (x > 1) c[x - 1][y] ^= 1;
    if (x < N) c[x + 1][y] ^= 1;
    if (y > 1) c[x][y - 1] ^= 1;
    if (y < N) c[x][y + 1] ^= 1;
}

void run(int tar, int k) {
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            b[i][j] = a[i][j];
        }
    }
    for (int i = 2; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            if (b[i - 1][j] != tar) {
                k ++;
                opt(b, i, j);
            }
        }
    }
    for (int j = 1; j <= N; j ++) {
        if (b[N][j] != tar) {
            k = 1e9;
        }
    }
    ans = ans > k ? k : ans;
}

void dfs(int i, int k) {
    if (i > N) {
        run(0, k);
        run(1, k);
        return;
    }
    dfs(i + 1, k);
    opt(a, 1, i);
    dfs(i + 1, k + 1);
    opt(a, 1, i);
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%s", a[i] + 1);
        for (int j = 1; j <= N; j ++) {
            a[i][j] = a[i][j] == 'B';
        }
    }
    ans = 1e9;
    dfs(1, 0);
    if (ans <= N * N) {
        printf("%d\n", ans);
    } else {
        printf("NO\n");
    }
    return 0;
}