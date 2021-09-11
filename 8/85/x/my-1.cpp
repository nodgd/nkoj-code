#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 40 + 5;
const int MAX_2N = 1 << 20 | 5;
const int P = 1000003;

struct Point {
    int x, y;
};
inline bool operator == (const Point &a, const Point &b) {
    return a.x == b.x && a.y == b.y;
}
inline bool operator < (const Point &a, const Point &b) {
    return a.x < b.x || a.x == b.x && a.y < b.y;
}
inline Point operator + (const Point &a, const Point &b) {
    return (Point) {a.x + b.x, a.y + b.y};
}
inline Point operator - (const Point &a, const Point &b) {
    return (Point) {a.x - b.x, a.y - b.y};
}
inline i64 operator * (const Point &a, const Point &b) {
    return a.x * b.y - a.y * b.x;
}

int N;
Point p[MAX_N], a[MAX_N];
i64 ans;

void dfs(int i, Point f, i64 res) {
    if (i == N && f.x == 0 && f.y == 0) ans = min(ans, res);
    if (i == N) return;
    dfs(i + 1, f + a[i], res + f * a[i]);
    dfs(i + 1, f, res + (p[i + 1] - f) * a[i]);
}

int main() {
    scanf("%d", &N);
    for (int i = 0; i < N; i ++) {
        scanf("%d%d", &p[i].x, &p[i].y);
    }
    p[N] = p[0];
    for (int i = 0; i < N; i ++) {
        ans += p[i] * p[i + 1];
        a[i] = p[i + 1] - p[i];
    }
    dfs(0, (Point) {0, 0}, 0);
    printf("%lld.%c%c\n", ans >> 2, "0257"[ans & 3], "05"[ans & 1]);
    return 0;
}