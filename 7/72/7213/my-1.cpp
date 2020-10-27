#include <bits/stdc++.h>

using namespace std;

typedef double f64;

const int MAX_N = 100000 + 5;
const int MAX_SEG = 1 << 18 | 5;
const f64 PI = 3.1415926535897932384626433832795;
const f64 EPS = 1e-10;

int N, n, ans;
f64 Ox, Oy, Px, Py, aa[MAX_N];
int at[MAX_N];
vector<f64> seg[MAX_SEG];
multiset<f64> s;

f64 read(f64 &px, f64 &py, f64 z = 0) {
    scanf("%lf%lf%lf", &px, &py, &z);
    z = 1 / (px + py + z), px *= z, py *= z;
    return abs(px - Ox) < EPS && abs(py - Oy) < EPS ? 
        233 : atan2(py - Oy, px - Ox);
}
#define ShunShiZhen(u, v) (u - PI < v && v < u || u + PI < v && v < u + PI + PI)
inline f64 angle_oppo(f64 x) {
    printf("oppo: x=%.3lf     s=", x);
    for (f64 xx: s) printf("%.3lf", xx);
    printf("\n");

    auto it = s.lower_bound(x - PI - EPS);
    printf("    %.3lf\n", it == s.end() ? 2333 : *it);
    if (it != s.end() && abs(abs(x - *it) - PI) < EPS) {
        return *it;
    }
    it = s.lower_bound(x + PI - EPS);
    printf("    %.3lf\n", it == s.end() ? 2333 : *it);
    if (it != s.end() && abs(abs(x - *it) - PI) < EPS) {
        return *it;
    }
    return 2333;
}
inline f64 angle_next(f64 x) {
    auto it = s.lower_bound(x - PI + EPS);
    if (it != s.end() && ShunShiZhen(x, *it)) {
        return *it;
    }
    it = s.lower_bound(x + PI + EPS);
    if (it != s.end() && ShunShiZhen(x, *it)) {
        return *it;
    }
    return 2333;
}
inline bool angle_push(f64 x) {
    printf("push %.3lf\n", x);
    f64 y, z;
    if (x == 233) {
        return ans = 1, false;
    } else if (ans > 2 && (y = angle_oppo(x)) != 2333) {
        return ans = 2, false;
    } else if (ans > 3) {
        if ((y = angle_next(x)) != 2333 && (z = angle_next(y)) != 2333 && ShunShiZhen(z, x)) {
            ans = 3;
        }
    }
    return s.insert(x), true;
}
#define mid (l + r >> 1)
void segment_insert(int i, int l, int r, int ml, int mr, int mk) {
    if (ml <= l && r <= mr) return (void) seg[i].push_back(mk);
    if (ml <= mid) segment_insert(i << 1, l, mid, ml, mr, mk);
    if (mid + 1 <= mr) segment_insert(i << 1 | 1, mid + 1, r, ml, mr, mk);
}
void segment_solve(int i, int l, int r) {
    printf("i=%d[%d,%d] s=", i, l, r);
    for (f64 x: s) printf("%.3lf,", x);
    printf("  seg=");
    for (int k: seg[i]) printf("%d,", k);
    printf("\n");

    if (l == r) return (void) printf("%d\n", ans & 3);
    int tmp = ans;
    for (int k: seg[i]) at[k] = angle_push(aa[k]);
    segment_solve(i << 1, l, mid);
    segment_solve(i << 1 | 1, mid + 1, r);
    for (int k: seg[i]) if (at[k]) s.erase(s.find(aa[k]));
    ans = tmp;
}

int main() {
    read(Ox, Oy);
    scanf("%d", &N);
    for (int i = 1, k; i <= N; i ++) {
        scanf("%s", &k);
        if ((k & 255) == 'A') {
            aa[++ n] = read(Px, Py);
            at[n] = i;
        } else {
            scanf("%d", &k);
            segment_insert(1, 1, N, at[k], i - 1, k);
            at[k] = 0;
        }
    }
    for (int i = 1; i <= n; i ++) {
        if (at[i]) {
            segment_insert(1, 1, N, at[i], N, i);
        }
    }
    ans = 4;
    segment_solve(1, 1, N);
    return 0;
}