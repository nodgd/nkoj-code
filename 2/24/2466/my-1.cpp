#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

int main() {
    long long n;
    scanf("%lld", &n);
    if (n % 4 == 0) n = n;
    else if (n % 4 == 1) n = 1;
    else if (n % 4 == 2) n = n + 1;
    else n = 0;
    printf("%lld\n", n);
    return 0;
}