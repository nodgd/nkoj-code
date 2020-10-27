#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 2000 + 5;

int N, X, Y;
int fath[MAX_N];
struct Point {
    int x, y;
    bool operator < (const Point &p) const {
        return x + y < p.x + p.y;
    }
} a[MAX_N];

int get_fath(int u) {
    return u == fath[u] ? u : fath[u] = get_fath(fath[u]);
}
bool check(i64 D2) {
    fath[N + 1] = N + 1;
    fath[N + 2] = N + 2;
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
        if (min(4ll * a[i].x * a[i].x, 4ll * (Y - a[i].y) * (Y - a[i].y)) < D2) {
            fath[get_fath(N + 1)] = i;
        }
        if (min(4ll * a[i].y * a[i].y, 4ll * (X - a[i].x) * (X - a[i].x)) < D2) {
            fath[get_fath(N + 2)] = i;
        }
        for (int j = 1; j < i; j ++) {
            if (1ll * (a[i].x - a[j].x) * (a[i].x - a[j].x) + 1ll * (a[i].y - a[j].y) * (a[i].y - a[j].y) < D2) {
                fath[get_fath(j)] = i;
            }
        }
        if (get_fath(N + 1) == get_fath(N + 2)) {
            return false;
        }
    }
    return true;
}

int main() {
    scanf("%d%d%d", &X, &Y, &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d", &a[i].x, &a[i].y);
    }
    sort(a + 1, a + 1 + N);
    i64 l = 0, r = min(4ll * X * X, 4ll * Y * Y);
    while (l < r) {
        i64 mid = (l + r + 1) >> 1;
        if (check(mid)) {
            l = mid;
        } else {
            r = mid - 1;
        }
    }
    printf("%.2lf\n", sqrt(l) * 0.5);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}