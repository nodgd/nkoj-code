#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, M, x[MAX_N], ans;

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &x[i]);
    }
    ans = 999999999;
    for (int i = 1; i <= N - M + 1; i ++) {
        int j = i + M - 1;
        if (x[j] < 0) {
            ans = min(ans, -x[i]);
        } else if (x[i] < 0) {
            ans = min(ans, -x[i] * 2 + x[j]);
            ans = min(ans, -x[i] + x[j] * 2);
        } else {
            ans = min(ans, x[j]);
        }
    }
    printf("%d\n", ans);
    return 0;
}