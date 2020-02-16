#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

typedef double f64;

const int MAX_N = 1000 + 5;

struct Vec2d {
    f64 x, y;
};
inline bool check(const Vec2d &a, const Vec2d &b, f64 d) {
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y) <= d * d + 1e-10;
}

int A, B;
f64 T;
Vec2d a[MAX_N];
int lin[MAX_N], vis[MAX_N], vis_, ans;
char e[MAX_N][MAX_N];

int hungary(int u) {
    for (int v = 1; v <= A; v ++) {
        if (e[u][v] && vis[v] != vis_) {
            vis[v] = vis_;
            if (!lin[v] || hungary(lin[v])) {
                lin[v] = u;
                return 1;
            }
        }
    }
    return 0;
}

int main() {
    scanf("%d%d%lf", &B, &A, &T);
    for (int i = 1; i <= A; i ++) {
        scanf("%lf%lf", &a[i].x, &a[i].y);
    }
    for (int j = 1; j <= B; j ++) {
        Vec2d b;
        f64 v;
        scanf("%lf%lf%lf", &b.x, &b.y, &v);
        for (int i = 1; i <= A; i ++) {
            e[j][i] = check(a[i], b, v * T);
        }
    }
    for (int i = 1; i <= B; i ++) {
        vis_ ++;
        ans += hungary(i);
    }
    printf("%d\n", ans);
    return 0;
}