#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 5000 + 5;

int N, X, Y, ans;
int ai[MAX_N], ad[MAX_N], au[MAX_N];
struct Point {
    int x, y;
    inline bool operator < (const Point &p) const {
        return x < p.x;
    }
} a[MAX_N];
inline bool cmp_by_y(int i, int j) {
    return a[i].y < a[j].y;
}

int main() {
    scanf("%d%d%d", &X, &Y, &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d", &a[i].x, &a[i].y);
        ai[i] = i;
    }
    ans = N ? 0 : X * Y;
    sort(a + 1, a + 1 + N);
    sort(ai + 1, ai + 1+ N, cmp_by_y);
    a[0].y = 0, a[N + 1].y = Y;
    au[0] = 1, ad[N + 1] = N;
    for (int i = 1; i <= N; i ++) {
        ad[ai[i]] = i > 0 ? ai[i - 1] : 0;
        au[ai[i]] = i < N ? ai[i + 1] : N + 1;
        ans = max(ans, X * (a[ai[i + 1]].y - a[ai[i]].y));
    }
    for (int i = 1; i <= N; i ++) {
        int d = 0, u = Y;
        for (int j = i - 1; j > 0; j --) {
            ans = max(ans, (a[i].x - a[j].x) * (u - d));
            if (a[j].y < a[i].y) {
                d = max(d, a[j].y);
            } else {
                u = min(u, a[j].y);
            }
        }
        ans = max(ans, a[i].x * (u - d));
        au[ad[i]] = au[i];
        ad[au[i]] = ad[i];
        ans = max(ans, (X - a[i].x) * (a[au[i]].y - a[ad[i]].y));
    }
    printf("%d\n", ans);
    return 0;
}