#include <bits/stdc++.h>

using namespace std;

int a[6][11];

int main() {
    for (int i = 1; i <= 5; i ++) {
        for (int j = 1; j <= 10; j ++) {
            scanf("%d", &a[i][j]);
        }
    }
    int ans_val = 1e9;
    string ans;
    static char buf[233];
    for (int i = 1; i <= 10; i ++) {
        for (int j = 1; j <= 10; j ++) {
            for (int k = 1; k <= 10 && i + j + k <= 23; k ++)  {
                for (int p = 1; p <= 10 && i + j + k + p <= 24; p ++) {
                    int q = 25 - i - j - k - p;
                    if (q <= 10) {
                        int t = a[1][i] + a[2][j] + a[3][k] + a[4][p] + a[5][q];
                        sprintf(buf, "%d %d %d %d %d%c", i, j, k, p, q, 0);
                        if (ans_val > t) {
                            ans_val = t;
                            ans = buf;
                        }
                    }
                }
            }
        }
    }
    printf("%d\n", ans_val);
    printf("%s\n", ans.c_str());
    return 0;
}