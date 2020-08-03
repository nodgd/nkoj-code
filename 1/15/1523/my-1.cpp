#include <bits/stdc++.h>

using namespace std;

int N;
struct Point {
    double x, y;
} a[25], b[25];
inline double get_dis(const Point &a, const Point &b) {
    return sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
}
double dis[25][25];
double f[1 << 20 | 5];

int main() {
    scanf("%d", &N);
    for (int i = 0; i < N; i ++) {
        scanf("%lf%lf", &a[i].x, &a[i].y);
    }
    for (int i = 0; i < N; i ++) {
        scanf("%lf%lf", &b[i].x, &b[i].y);
    }
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < N; j ++) {
            dis[i][j] = get_dis(a[i], b[j]);
        }
    }
    for (int S = 1; S < 1 << N; S ++) {
        f[S] = 1e100;
        int i = __builtin_popcount(S) - 1;
        for (int j = 0; j < N; j ++) {
            if (S >> j & 1) {
                f[S] = min(f[S], f[S ^ 1 << j] + dis[i][j]);
            }
        }
    }
    printf("%.3lf\n", f[(1 << N) - 1]);
    return 0;
}