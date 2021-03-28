#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 1000 + 5;

struct Point {
    int x, y;
    Point() : x(0), y(0) {}
    Point(int x_, int y_) : x(x_), y(y_) {}
    inline void read() { scanf("%d%d", &x, &y); }
};
inline Point operator + (const Point &a, const Point &b) {
    return Point(a.x + b.x, a.y + b.y);
}
inline Point operator - (const Point &a, const Point &b) {
    return Point(a.x - b.x, a.y - b.y);
}
inline Point operator * (const Point &a, int b) {
    return Point(a.x * b, a.y * b);
}
inline i64 operator * (const Point &a, const Point &b) {
    return 1ll * a.x * b.y - 1ll * a.y * b.x;
}
inline i64 operator % (const Point &a, const Point &b) {
    return 1ll * a.x * b.x + 1ll * a.y + b.y;
}
inline bool operator == (const Point &a, const Point &b) {
    return a.x == b.x && a.y == b.y;
}

int check_intersect(const Point &a, const Point &b, const Point &c, const Point &d) {
    if (max(a.x, b.x) < min(c.x, d.x)) return 0;
    if (max(c.x, d.x) < min(a.x, b.x)) return 0;
    if (max(a.y, b.y) < min(c.y, d.y)) return 0;
    if (max(c.y, d.y) < min(a.y, b.y)) return 0;
    i64 ta = (c - a) * (d - a), tb = (c - b) * (d - b);
    ta = ta > 0 ? 1 : ta < 0 ? -1 : 0;
    tb = tb > 0 ? 1 : tb < 0 ? -1 : 0;
    if (ta * tb > 0) return 0;
    i64 tc = (a - c) * (b - c), td = (a - d) * (b - d);
    tc = tc > 0 ? 1 : tc < 0 ? -1 : 0;
    td = td > 0 ? 1 : td < 0 ? -1 : 0;
    if (tc * td > 0) return 0;
    return 1;
}

int A, B, X;
Point a[MAX_N], b[MAX_N][3];
i64 sb[MAX_N];

int main() {
    {
        int x = 0;
        FILE *f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &x);
            fclose(f);
        }
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", x + 1);
        fclose(f);
        srand(x);
        for (int i = 1; i <= 1e9; i += rand());
    }
    A = 30;
    B = 30;
    X = 50;
    for (int i = 1; i <= B; i ++) {
        while (1) {
            for (int j = 0; j < 3; j ++) {
                b[i][j].x = (rand() << 15 | rand()) % (X + 1);
                b[i][j].y = (rand() << 15 | rand()) % (X + 1);
            }
            sb[i] = abs((b[i][1] - b[i][0]) * (b[i][2] - b[i][0]));
            if (sb[i] > X * X * 2 / B || sb[i] == 0) continue;
            bool ok = 1;
            for (int ii = 1; ii < i && ok; ii ++) {
                for (int j = 0; j < 3 && ok; j ++) {
                    for (int jj = 0; jj < 3 && ok; jj ++) {
                        if (check_intersect(b[i][j], b[i][(j + 1) % 3], b[ii][jj], b[ii][(jj + 1) % 3])) {
                            ok = 0;
                        }                        
                    }
                }
            }
            if (!ok) continue;
            break;
        }
        // for (int j = 0; j < 3; j ++) {
        //     printf("%d %d%c", b[i][j].x, b[i][j].y, j < 2 ? ' ' : '\n');
        // }
    }
    for (int i = 1; i <= A; i ++) {
        while (1) {
            a[i].x = (rand() << 15 | rand()) % (X + 1);
            a[i].y = (rand() << 15 | rand()) % (X + 1);
            bool ok = 1;
            for (int ii = 1; ii <= B && ok; ii ++) {
                i64 s = 0;
                for (int j = 0; j < 3; j ++) {
                    s += abs((b[ii][j] - a[i]) * (b[ii][(j + 1) % 3] - a[i]));
                }
                if (s == sb[ii]) ok = 0;
            }
            for (int j = 1; j < i && ok; j ++) {
                if (a[i] == a[j]) ok = 0;
                for (int k = 1; k < j && ok; k ++) {
                    if ((a[j] - a[i]) * (a[k] - a[i]) == 0) {
                        ok = 0;
                    }
                }
            }
            if (!ok) continue;
            break;
        }
        // printf("%d %d\n", a[i].x, a[i].y);
    }
    freopen("datax.in", "w", stdout);
    printf("%d %d\n", A, B);
    for (int i = 1; i <= A; i ++) {
        printf("%d %d\n", a[i].x, a[i].y);
    }
    for (int i = 1; i <= B; i ++) {
        for (int j = 0; j < 3; j ++) {
            printf("%d %d%c", b[i][j].x, b[i][j].y, j < 2 ? ' ' : '\n');
        }
    }
    return 0;
}