#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 1500 + 5;

int N, n;
i64 c[MAX_N][5], ans;

struct Point {
    int x, y;
    inline Point operator - (const Point &b) const {
        return (Point) {x - b.x, y - b.y};
    }
    inline i64 operator * (const Point &b) const {
        return 1ll * x * b.y - 1ll * y * b.x;
    }
} a[MAX_N], b[MAX_N << 1];

inline bool cmp(const Point &u, const Point &v) {
    int u_ = u.y < 0 || u.y == 0 && u.x > 0;
    int v_ = v.y < 0 || v.y == 0 && v.x > 0;
    return u_ < v_ || u_ == v_ && u * v > 0;
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d", &a[i].x, &a[i].y);
    }
    for (int i = 0; i <= N; i ++) {
        c[i][0] = 1;
        for (int j = 1; j <= i && j <= 4; j ++) {
            c[i][j] = c[i - 1][j - 1] + c[i - 1][j];
        }
    }
    for (int k = 1; k <= N; k ++) {
        n = 0;
        for (int i = 1; i <= N; i ++) {
            if (i != k) {
                b[++ n] = a[i] - a[k];
            }
        }
        sort(b + 1, b + n + 1, cmp);
        for (int i = 1; i <= n; i ++) {
            b[n + i] = b[i];
        }
        ans += c[n][3];
        for (int i = 1, j = 1; i <= n; i ++) {
            for (j += j == i; j < i + n && b[i] * b[j] > 0; j ++);
            ans -= c[j - i - 1][2];
        }
    }
    ans = ans * 1 + (c[N][4] - ans) * 2;
    printf("%.6lf\n", 3 + 1.0 * ans / c[N][3]);
    return 0;
}