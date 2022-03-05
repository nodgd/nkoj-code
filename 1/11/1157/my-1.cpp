#include <bits/stdc++.h>

using namespace std;

int main() {
    int K, N, ans = 0;
    scanf("%d%d", &K, &N);
    for (int i = 30; i >= 0; i --) {
        ans *= K;
        ans += N >> i & 1;
    }
    printf("%d\n", ans);
    return 0;
}