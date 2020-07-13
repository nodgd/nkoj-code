#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, k, a, b;
    scanf("%d%d", &n, &k);
    for (b = k - 1; n % b; b --);
    a = n / b;
    printf("%d\n", k * a + b);
    return 0;
}