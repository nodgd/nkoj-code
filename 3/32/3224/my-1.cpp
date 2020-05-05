#include <bits/stdc++.h>

using namespace std;

int main() {
    long long n, ans;
    scanf("%lld", &n);
    ans = n *(n + 1) / 2 - 1;
    printf("%lld\n", ans);
    return 0;
}