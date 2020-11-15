#include <bits/stdc++.h>

using namespace std;

int gcd(int a, int b) {
    return b ? gcd(a, b) : a;
}

void solve(int a, int b, int c, int d, int &p, int &q) {
    if (d >= c) {
        int t = d / c;
        solve(a, b - a * t, c, d - t * c, p, q);
        q += t * p;
    } else if (d == 0) {
        p = a / b + 1, q = 1;
    } else if (b > a) {
        p = 1, q = 1;
    } else {
        solve(d, c, b, a, q, p);
    }
}

int main() {
    int n, a, b, c, d, p, q, t;
    scanf("%d", &n);
    while (n --) {
        scanf("%d%d%d%d", &a, &b, &c, &d);
        solve(a, b, c, d, p, q);
        printf("%d %d\n", p, q);
    }
    return 0;
}