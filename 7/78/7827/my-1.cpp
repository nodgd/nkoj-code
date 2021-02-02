#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, ans, a[MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    sort(a + 1, a + 1 + N, greater<int>());
    ans = N;
    for (int i = 1; i <= N; i ++) {
        ans = min(ans, i - 1 + a[i]);
    }
    printf("%d\n", ans);
    return 0;
}