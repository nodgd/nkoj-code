#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100 + 5;
const int INF32 = 999999999;

int N, f[MAX_N][4];
char a[2][MAX_N];

inline int max(int a, int b, int c = -INF32, int d = -INF32) {
    a = a < b ? b : a;
    a = a < c ? c : a;
    a = a < d ? d : a;
    return a;
}

int main() {
    scanf("%s%s", a[0] + 1, a[1] + 1);
    N = strlen(a[0] + 1);
    f[0][0] = -INF32;
    f[0][1] = -INF32;
    f[0][2] = -INF32;
    f[0][3] = 0;
    for (int i = 1; i <= N; i ++) {
        int t = max(f[i - 1][0], f[i - 1][1], f[i - 1][2], f[i - 1][3]);
        if (a[0][i] == '0' && a[1][i] == '0') {
            f[i][0] = t;
            f[i][1] = f[i - 1][0] + 1;
            f[i][2] = f[i - 1][0] + 1;
            f[i][3] = max(f[i - 1][0], f[i - 1][1], f[i - 1][2]) + 1;
        } else if (a[0][i] == 'X' && a[1][i] == '0') {
            f[i][0] = -INF32;
            f[i][1] = t;
            f[i][2] = -INF32;
            f[i][3] = f[i - 1][0] + 1;
        } else if (a[0][i] == '0' && a[1][i] == 'X') {
            f[i][0] = -INF32;
            f[i][1] = -INF32;
            f[i][2] = t;
            f[i][3] = f[i - 1][0] + 1;
        } else if (a[0][i] == 'X' && a[1][i] == 'X') {
            f[i][0] = -INF32;
            f[i][1] = -INF32;
            f[i][2] = -INF32;
            f[i][3] = t;
        }
    }
    int ans = max(f[N][0], f[N][1], f[N][2], f[N][3]);
    printf("%d\n", ans);
    return 0;
}