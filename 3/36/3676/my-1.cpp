#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}

typedef long long i64;

i64 exgcd(i64 a, i64 b, i64 &x, i64 &y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    } else {
        int d = exgcd(b, a % b, y, x);
        y -= a / b * x;
        return d;
    }
}

int main() {
    i64 a, b, c, x, y, d, ans;
    scanf("%lld%lld%lld", &a, &b, &c);

    //不妨a>=b
    if (a < b) swap(a, b);
    d = exgcd(a, b, x, y);

    //a,b互质方便计算
    a /= d;
    b /= d;
    c /= d;

    //ax+by=1且y>=0的第一组解
    if (y < 0) {
        x -= b;
        y += a;
    }

    //ax+by=c且y>=0的第一组解
    y = y * c % a;
    x = (c - b * y) / a;
    ans = abs(x) + abs(y);

    //ax+by=c且y<0的第一组解
    y -= a;
    x += b;
    ans = min(ans, abs(x) + abs(y));

    printf("%lld\n", ans);
    return 0;
}