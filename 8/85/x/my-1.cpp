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
    return 1ll * a.x * b.y - 1ll * a.y * b.x;
}

int N;
Point p[MAX_N], a[MAX_N];
i64 ans;
string s, ans_s;

void dfs(int i, Point f0, Point f1, i64 res) {
    if (i == N) {
        if (f0.x == 0 && f0.y == 0 && ans > res) {
            ans = res, ans_s = s;
        }
        return ;
    }
    s[i] = '0';
    dfs(i + 1, f0, f1 + a[i] + a[i], res + f1 * (a[i] + a[i]));
    s[i] = '1';
    dfs(i + 1, f0 + a[i], f1 + a[i], res + (f0 + f1) * a[i]);
    s[i] = '2';
    dfs(i + 1, f0 + a[i] + a[i], f1, res + f0 * (a[i] + a[i]));
    s[i] = '_';
}

int main() {
    scanf("%d", &N);
    for (int i = 0; i < N; i ++) {
        scanf("%d%d", &p[i].x, &p[i].y);
        printf("P%d=(%d,%d)\n", i, p[i].x, p[i].y);
    }
    for (int i = N - 1; i >= 0; i --) {
        p[i] = p[i] - p[0];
        ans += p[i] * p[i + 1];
        a[i] = p[i + 1] - p[i];
        // printf("a[%d]=(%d,%d)\n", i, a[i].x, a[i].y);
    }
    ans <<= 1;
    printf("ans0=%lld.%03d\n", ans >> 3, (ans & 7) * 125);

    s.resize(N, '_');
    dfs(0, (Point) {0, 0}, (Point) {0, 0}, 0);
    printf("%lld.%03d\n", ans >> 3, (ans & 7) * 125);
    printf("ans_s=%s\n", ans_s.c_str());

    return 0;
}