#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100 + 5;

int N, a[MAX_N][MAX_N], b[MAX_N][MAX_N], K;

int main(int argc, char* argv[]) {
    if (argc == 3) {
        freopen(argv[1], "r", stdin);
        freopen(argv[2], "wb", stdout);
    }

    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            scanf("%d", &a[i][j]);
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            scanf("%d", &b[i][j]);
            K += abs(a[i][j] - b[i][j]);
        }
    }
    printf("%d\n", K);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            int d = abs(a[i][j] - b[i][j]);
            char c = a[i][j] > b[i][j] ? '+' : '-';
            for (; d --; ) {
                printf("%d %d %c\n", i, j, c);
            }
        }
    }
    return 0;
}