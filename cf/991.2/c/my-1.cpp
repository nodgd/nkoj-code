#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

i64 check(i64 n, i64 k) {
    i64 s = 0;
    while (n) {
        s += k <= n ? k : n;
        n -= k <= n ? k : n;
        n -= n / 10;
    }
    return s;
}

int main() {
    i64 n, l, r;
    scanf("%lld", &n);
    l = 1, r = n;
    while (l < r) {
        i64 mid = l + r >> 1;
        if (check(n, mid) * 2 >= n) {
            r = mid;
        } else {
            l = mid + 1;
        }
    }
    printf("%lld\n", l);
    return 0;
}