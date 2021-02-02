#include <bits/stdc++.h>

using namespace std;

int main() {
    long long N, ans;
    scanf("%lld", &N);
    ans = (N - 1) * (N - 2) * (N - 3) / 6;
    N -= N - 1 >> 1;
    ans -= 2 * (N - 1) * (N - 2) * (N - 3) / 3;
    printf("%lld\n", ans);
    return 0;
}