#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;

int N, f[MAX_N], ans;

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        for (int j = i + i; j <= N; j += i) {
            f[j] ++;
        }
        ans += f[i] * (N / i - 1);
    }
    printf("%lld\n", ans);
    return 0;
}