#include <bits/stdc++.h>
using namespace std;
typedef __int128_t i128;

struct Point { i128 x, y; } a[105], u, v, w;
int N, n, c[105];
i128 ans, d, s, t;

i128 aBs(i128 a) { return a > 0 ? a : -a; }
i128 gcd(i128 a, i128 b) { for (i128 t; b; t = a, a = b, b = t % a); return a; }
i128 exgcd(i128 a, i128 b, i128 &x, i128 &y) { return b ? (d = exgcd(b, a % b, y, x), y -= a / b * x, d) : (x = 1, y = 0, a); }
i128 cross(Point a, Point b, Point c) { return (b.x - a.x) * (c.y - a.y) - (c.x - a.x) * (b.y - a.y); }

int main() {
    for (int i = scanf("%d", &N), x, y; i <= N; i ++) scanf("%d%d", &x, &y), a[i].x = x, a[i].y = y;
    for (int i = 1; i <= N; i ++) a[i].x -= a[N].x, a[i].y -= a[N].y;
    sort(a + 1, a + 1 + N, [&] (Point a, Point b) { return a.x < b.x || a.x == b.x && a.y < b.y; });
    for (int i = 1; i <= N; c[++ n] = i ++)
    for (; n >= 2 && cross(a[c[n - 1]], a[c[n]], a[i]) < 0; n --);
    for (int i = N - 1, n_ = n; i >= 1; c[++ n] = i --)
    for (; n - n_ >= 1 && cross(a[c[n - 1]], a[c[n]], a[i]) < 0; n --);
    for (int i = 1; i < n; ans += (t & -t) << 1, i ++) t = gcd(a[c[i]].x - a[c[i + 1]].x, a[c[i]].y - a[c[i + 1]].y);
    d = exgcd(a[1].y, a[2].y, s, t);
    u.x = aBs((a[1].x * a[2].y - a[2].x * a[1].y) / d);
    v.x = s * a[1].x + t * a[2].x, v.y = d;
    if (v.y < 0) v.x = -v.x, v.y = -v.y;
    for (int i = 3; i <= N; i ++) {
        d = exgcd(v.y, a[i].y, s, t);
        w.x = aBs((v.x * a[i].y - a[i].x * v.y) / d);
        v.x = s * v.x + t * a[i].x, v.y = d;
        if (v.y < 0) v.x = -v.x, v.y = -v.y;
        u.x = gcd(u.x, w.x);
    }
    for (u.x /= u.x & -u.x; ~v.y & 1; v.x >>= 1, v.y >>= 1) v.x += v.x & 1 ? u.x : 0;
    d = u.x * v.y - v.x * u.y;
    for (int i = 1; i <= N; i ++) a[i].x = (a[i].x * v.y - v.x * a[i].y) / d, a[i].y = (u.x * a[i].y - a[i].x * u.y) / d;
    for (int i = 1; i < n; i ++) ans += cross(a[0], a[c[i]], a[c[i + 1]]) - aBs(gcd(a[c[i]].x - a[c[i + 1]].x, a[c[i]].y - a[c[i + 1]].y));
    printf("%lld\n", (long long)(ans + 2 >> 1));
    return 0;
}