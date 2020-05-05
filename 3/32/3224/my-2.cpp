#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;

int N, M, n;
int a[MAX_N][MAX_N];
int b[MAX_N * MAX_N];

int main() {
    N = 13;
    M = N * (N + 1) / 2 - 1;
    n = N >> 1;
    int x = 1, y = N * N;
    for (int i = 1; i <= n; i ++) {
        for (int j = 1; j <= n; j ++) {
            a[i][j] = x ++;
            a[N + 1 - i][N + 1 - j] = y --;
        }
    }
    for (int i = 1; i <= n; i ++) {
        a[i][n + 1] = x ++;
        a[n + 1][N + 1 - i] = y --;
    }
    for (int i = 1; i <= n; i ++) {
        a[n + 1][i] = x ++;
        a[N + 1 - i][n + 1] = y --;
    }
    b[a[n + 1][n + 1] = N * N + 1 >> 1] = 1;
    for (int i = 1; i <= n; i ++) {
        b[a[N][i] = a[1][i] + M] = 1;
        b[a[1][N + 1 - i] = a[N][N + 1 - i] - M] = 1;
    }
    for (int i = 2; i <= n; i ++) {
        b[a[N + 1 - i][1] = a[N + 1 - i][N] - M] = 1;
        b[a[i][N] = a[i][1] + M] = 1;
    }


    int yy = y;
    for (int i = N - 1; i >= n + 2; i --) {
        for (int j = n; j >= 2 ; j --) {
            for (; y > a[i][1] && (b[y] || y >= a[N][j]); y --);
            if (y <= a[i][1]) {
                printf("i=%d,j=%d,y=%d,break1\n", i, j, y);
                break;
            }
            b[a[i][j] = y --] = 1;
        }
    }
    y = yy;
    for (int i = n; i >= 2; i --) {
        for (int j = N - 1; j >= n + 2 ; j --) {
            for (; y > a[1][j] && (b[y] || y >= a[i][N]); y --);
            if (y <= a[1][j]) {
                printf("i=%d,j=%d,y=%d,break2\n", i, j, y);
                break;
            }
            b[a[i][j] = y --] = 1;
        }
    }
    // int xx = x;
    // for (int j = 2; j <= n - 1; j ++) {
    //     for (int i = n + 2; i <= N - 1 && i + j <= N + 1; i ++) {
    //         for (; b[x] || x < 1)
    //     }
    // }
    // for (int j = n + 2; j <= N - 1; j ++) {
    //     for (int i = 2; i <= n && i + j <= N + 1; i ++) {
    //         for (; b[x] || x <= a[)
    //     }
    // }

    printf("N=%d, M=%d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int a0 = 1e9, a1 = -1e9;
        for (int j = 1; j <= N; j ++) {
            printf(" %3d ", a[i][j]);
            a0 = a[i][j] && a0 > a[i][j] ? a[i][j] : a0;
            a1 = a[i][j] && a1 < a[i][j] ? a[i][j] : a1;
        }
        printf("  [%3d]\n", a1 - a0);
    }
    for (int j = 1; j <= N; j ++) {
        int a0 = 1e9, a1 = -1e9;
        for (int i = 1; i <= N; i ++) {
            a0 = a[i][j] && a0 > a[i][j] ? a[i][j] : a0;
            a1 = a[i][j] && a1 < a[i][j] ? a[i][j] : a1;
        }
        printf("[%3d]", a1 - a0);
    }

    return 0;
}