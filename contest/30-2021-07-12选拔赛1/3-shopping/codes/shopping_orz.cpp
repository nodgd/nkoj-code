#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;

int N, a[MAX_N];
long long ans;

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    sort(a + 1, a + 1 + N);
    for (int i = 1; i <= N + 1 >> 1; i ++) {
        ans += a[i];
    }
    printf("%lld\n", ans);
    return 0;
}