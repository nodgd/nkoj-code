#include <bits/stdc++.h>

using namespace std;

typedef double f64;

const int MAX_N = 50 + 5;

int N;
f64 a[MAX_N], A0, ans;

void dfs(int i, f64 A) {
    if (i == 0) {
        ans = min(ans, A);
        return;
    }
    if (A >= a[i]) {
        dfs(i - 1, A - a[i]);
    }
    dfs(i - 1, A);
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%lf", &a[i]);
    }
    scanf("%lf", &A0);
    sort(a + 1, a + 1 + N);
    ans = A0;
    dfs(N, A0);
    printf("%.5lf\n", ans);
    return 0;
}