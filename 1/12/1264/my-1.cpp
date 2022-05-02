#include <bits/stdc++.h>

using namespace std;

typedef double f64;
const int MAX_N = 100 + 5;
const f64 PI = acos(-1);

int N;
f64 R, ans;
struct Point {
    f64 x, y;
    bool operator < (const Point &t) const {
        return x < t.x || x == t.x && y < t.y;
    }
} p[MAX_N];
int c[MAX_N], n;

f64 cross(int i, int j, int k) {
    return (p[j].x - p[i].x) * (p[k].y - p[i].y) - (p[k].x - p[i].x) * (p[j].y - p[i].y);
}
f64 get_dis(int i, int j) {
    return sqrt((p[i].x - p[j].x) * (p[i].x - p[j].x) + (p[i].y - p[j].y) * (p[i].y - p[j].y));
}

int main() {
    scanf("%d%lf", &N, &R);
    ans = R * 2 * PI;
    for (int i = 1; i <= N; i ++) {
        scanf("%lf%lf", &p[i].x, &p[i].y);
    }
    sort(p + 1, p + 1 + N);
    c[n = 1] = 1;
    for (int i = 2; i <= N; i ++) {
        for (; n >= 2 && cross(c[n - 1], c[n], i) <= 0; n --);
        c[++ n] = i;
    }
    for (int i = 2; i <= n; i ++) {
        ans += get_dis(c[i - 1], c[i]);
    }
    c[n = 1] = 1;
    for (int i = 2; i <= N; i ++) {
        for (; n >= 2 && cross(c[n - 1], c[n], i) >= 0; n --);
        c[++ n] = i;
    }
    for (int i = 2; i <= n; i ++) {
        ans += get_dis(c[i - 1], c[i]);
    }
    printf("%.2lf\n", ans);
    return 0;
}