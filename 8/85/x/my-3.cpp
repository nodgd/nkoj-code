#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
typedef double f64;
const int MAX_N = 40 + 5;

struct Point {
    f64 x, y;
    Point() {
        x = 0, y = 0;
    }
    Point(f64 x_, f64 y_) {
        x = x_, y = y_;
    }
};
inline bool operator == (const Point &a, const Point &b) {
    return a.x == b.x && a.y == b.y;
}
inline bool operator < (const Point &a, const Point &b) {
    return a.x < b.x || a.x == b.x && a.y < b.y;
}
inline Point operator + (const Point &a, const Point &b) {
    return Point(a.x + b.x, a.y + b.y);
}
inline Point operator - (const Point &a, const Point &b) {
    return Point(a.x - b.x, a.y - b.y);
}
inline Point operator * (const Point &a, f64 b) {
    return Point(a.x * b, a.y * b);
}
inline f64 operator * (const Point &a, const Point &b) {
    return a.x * b.y - a.y * b.x;
}

int N;
Point p[MAX_N], a[MAX_N];
mt19937 Rand;

inline f64 Rand01() {
    return (f64)Rand() / Rand.max();
}

struct State {
    f64 s, x[MAX_N];
    State() {
        memset(this, 0, sizeof(*this));
    }
    void calcul() {
        s = 0;
        Point b0, b1;
        for (int i = 0; i < N; i ++) {
            s += b0 * a[i] * x[i];
            s += b1 * a[i] * (1 - x[i]);
            b0 = b0 + a[i] * x[i];
            b1 = b1 + a[i] * (1 - x[i]);
        }
    }
    void random() {
        while (1) {
            for (int i = 0; i < N - 2; i ++) {
                x[i] = Rand01();
            }
            Point b0;
            for (int i = 0; i < N - 2; i ++) {
                b0 = b0 + a[i] * x[i];
            }
            f64 u = a[N - 2].x * a[N - 1].y - a[N - 1].x * a[N - 2].y;
            f64 v = -b0.x * a[N - 1].y - -b0.y * a[N - 1].x;
            f64 w = a[N - 2].x * -b0.y - a[N - 1].x * -b0.y;
            x[N - 2] = v / u;
            x[N - 1] = w / u;
            if (x[N - 2] < 0 || x[N - 2] > 1) continue;
            if (x[N - 1] < 0 || x[N - 1] > 1) continue;
            break;
        }
    }
    void random_from(const State &s, f64 d) {
        while (1) {
            for (int i = 0; i < N - 2; i ++) {
                x[i] = s.x[i] + Rand01() * d - d * 0.5;
                x[i] = min(max(x[i], 0.0), 1.0);
            }
            Point b0;
            for (int i = 0; i < N - 2; i ++) {
                b0 = b0 + a[i] * x[i];
            }
            f64 u = a[N - 2].x * a[N - 1].y - a[N - 1].x * a[N - 2].y;
            f64 v = -b0.x * a[N - 1].y - -b0.y * a[N - 1].x;
            f64 w = a[N - 2].x * -b0.y - a[N - 1].x * -b0.y;
            x[N - 2] = v / u;
            x[N - 1] = w / u;
            if (x[N - 2] < 0 || x[N - 2] > 1) continue;
            if (x[N - 1] < 0 || x[N - 1] > 1) continue;
            break;
        }
    }
    void print() {
        printf("{%.3lf,[", s);
        for (int i = 0; i < N; i ++) {
            printf("%2lf,", x[i]);
        }
        printf("]}");
    }
} now, tmp, ans;

int main() {
    scanf("%d", &N);
    for (int i = 0; i < N; i ++) {
        scanf("%lf%lf", &p[i].x, &p[i].y);
        printf("P%d=(%lf,%lf)\n", i, p[i].x, p[i].y);
    }
    for (int i = N - 1; i >= 0; i --) {
        p[i] = p[i] - p[0];
        a[i] = p[i + 1] - p[i];
        // printf("a[%d]=(%d,%d)\n", i, a[i].x, a[i].y);
    }
    for (int i = 0; i < N; i ++) {
        ans.x[i] = 0.5;
    }
    ans.calcul();
    Rand.seed(time(0));

    for (int round = 1; round <= 100; round ++) {
        now.random();
        now.calcul();
        for (f64 d = 0.4; d > 1e-10; d *= 0.998) {
            tmp.random_from(now, d);
            tmp.calcul();
            if (now.s > tmp.s || now.s <= tmp.s && Rand01() < exp((now.s - tmp.s) / (d * 10))) {
                now = tmp;
            }
            if (ans.s > now.s) {
                ans = now;
            }
            // printf("d=%.6lf, now=", d), now.print(), printf("\n");
        }
        printf("now1="), now.print(), printf("\n");
        for (f64 d = 0.1; d > 1e-10; d *= 0.998) {
            tmp.random_from(now, d);
            tmp.calcul();
            if (now.s > tmp.s || now.s <= tmp.s && Rand01() < exp((now.s - tmp.s) / sqrt(d))) {
                now = tmp;
            }
            if (ans.s > now.s) {
                ans = now;
            }
            // printf("d=%.6lf, now=", d), now.print(), printf("\n");
        }
        printf("now2="), now.print(), printf("\n");
    }
    printf("ans="), ans.print(), printf("\n");
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}