#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <algorithm>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    printf("%s\n", rep);
    exit(0);
}

typedef long long i64;
typedef double f64;
const int Z = 1e8;
int T, S;

struct Point {
    int x, y;
    Point() : x(0), y(0) {}
    Point(int x_, int y_) : x(x_), y(y_) {}
    Point operator + (const Point &b) const {
        return Point(x + b.x, y + b.y);
    }
    Point operator - (const Point &b) const {
        return Point(x - b.x, y - b.y);
    }
    i64 operator * (const Point &b) const {
        return 1ll * x * b.y - 1ll * b.x * y;
    }
    i64 operator % (const Point &b) const {
        return 1ll * x * b.x + 1ll * y * b.y;
    }
    bool operator < (const Point &b) const {
        return x < b.x || x == b.x && y < b.y;
    }
    void read() {
        if (fscanf(fout, "%d%d", &x, &y) != 2) {
            quitf(0, "invalid output, expect %%d");
        }
        if (x < 0 || x > Z || y < 0 || y > Z) {
            quitf(0, "invalid output, out of range [0, 1e8]");
        }
    }
};

i64 sgcd(i64 n, i64 a, i64 b, i64 c) {
    i64 res = 0;
    if (a >= c || b >= c) {
        res += (a / c) * (n * (n + 1) >> 1);
        res += (b / c) * (n + 1);
        a %= c, b %= c;
    }
    if (a * n + b >= c) {
        i64 m = (a * n + b) / c - 1;
        res += n * (m + 1);
        res -= sgcd(m, c, c - b - 1, a);
    }
    return res;
}
i64 sgcd_lr(i64 l, i64 r, i64 a, i64 b, i64 c) {
    printf("    sgcd_lr: l=%lld,r=%lld, a=%lld,b=%lld,c=%lld\n", l, r, a, b, c);
    return a >= 0 ? 
    sgcd(r - l - 1, a, b + l * a, c) :
    sgcd(r - l - 1, -a, b + r * a, c);
}

i64 count_grid(int xr, int x1, int y1, int x2, int y2) {
    if (xr <= 0) return;
    if (y1 < 0) y1 = -y1, y2 = -y2;
    if (1ll * x1 * y2 - 1ll * x2 * y1 > 0) swap(x1, x2), swap(y1, y2);
    f64 k1 = 1.0 * y1 / x1, k2 = 1.0 * y2 / x2;
    int xl = ceil(1.0 / (k1 - k2));
    if (xl == xr) return 0;
    i64 s = 0;
    s += sgcd_lr(xl, xr, y1, 0 x1);
    if (y2 >= 0) {
        
    } else {
        s += sgcdl_lr(xl, xr, -y2, 0, x2);
    }
}

void check_triangle() {
    Point a, b, c;
    a.read(), b.read(), c.read();
    if (b < a) swap(a, b);
    if (c < a) swap(a, c);
    if (c < b) swap(b, c);
    i64 s = (b - a) * (c - a);
    if (s > 0) b = a + c - b;
    if (abs(s) != S) quitf(0, "wrong answer, area of triangle != S/2");
    printf("S=%d, a=(%d,%d), b=(%d,%d), c=(%d,%d)\n", S, a.x, a.y, b.x, b.y, c.x, c.y);
    s = 0;
    s += count_grid(b.x - a.x, b.x - a.x, b.y - a.y, c.x - a.x, c.y - a.y);
    s += count_grid(c.x - b.x, c.x - b.x, b.y - c.y, c.x - a.x, a.y - c.y);
    if (s != 1) quitf(0, "wrong answer, count of grid != 1");
}
int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d", &S);
        if (fscanf(fout, "%s", &buf) != 1) {
            quitf(0, "invalid output, expect 'Yes' or 'No'");
        }
        if (S <= 3 || S == 5 || S == 7) {
            if (strcmp(buf, "No")) {
                quitf(0, "wrong answer, expect 'No'");
            }
        } else {
            if (strcmp(buf, "Yes")) {
                quitf(0, "wrong anwer, expect 'Yes'");
            }
            check_triangle();
        }
    }

    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}