#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

int main() {
    i64 N;
    scanf("%lld", &N);
    for (int n = 2; ; n ++) {
        int m = (n * (n - 1) >> 1) - n + 1;
        if (m > 60 || (N >> m) == 0) {
            printf("%d\n", n);
            break;
        }
    }
    return 0;
}