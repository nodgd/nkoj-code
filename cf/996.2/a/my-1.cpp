#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, ans;
    scanf("%d", &n);
    ans = n / 100;
    ans += n % 100 / 20;
    ans += n % 20 / 10;
    ans += n % 10 / 5;
    ans += n % 5;
    printf("%d\n", ans);
    return 0;
}