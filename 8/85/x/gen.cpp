#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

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

const int MAX_N = 100000 + 5;

int N, X;
Point p[MAX_N + 5], q[MAX_N + 5];
int cu[MAX_N], nu, cd[MAX_N], nd;
int c[MAX_N];


int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    int N_ = 10;
    do {
        N = N_ * 10, X = 15;
        for (int i = 1; i <= N; i ++) {
            do {
                p[i].x = (rand() << 15 | rand()) % (X + 1);
                p[i].y = (rand() << 15 | rand()) % (X + 1);
            } while (1ll * (p[i].x - X / 2) * (p[i].x - X / 2) + 1ll * (p[i].y - X / 2) * (p[i].y - X / 2) > 1ll * X * X / 4);
        }
        sort(p + 1, p + 1 + N);
        cu[nu = 1] = 1;
        for (int i = 2; i <= N; i ++) {
            for (; nu > 1 && (p[cu[nu]] - p[cu[nu - 1]]) * (p[i] - p[cu[nu - 1]]) >= 0; nu --);
            cu[++ nu] = i;
        }
        cd[nd = 1] = 1;
        for (int i = 2; i <= N; i ++) {
            for (; nd > 1 && (p[cd[nd]] - p[cd[nd - 1]]) * (p[i] - p[cd[nd - 1]]) <= 0; nd --);
            cd[++ nd] = i;
        }
        assert(cd[1] == cu[1]);
        assert(cd[nd] == cu[nu]);
        // printf("nd=%d, nu=%d\n", nd, nu);
        for (int i = nu - 1; i >= 2; i --) {
            cd[++ nd] = cu[i];
        }
        // for (int i = 1; i <= nd; i ++) {
        //     printf("%d,", cd[i]);
        // }
        // printf("\n");
        // for (int i = 3; i <= nd; i ++) {
        //     assert(cd[i - 1] != cd[i]);
        //     i64 t = (p[cd[i - 1]] - p[cd[i - 2]]) * (p[cd[i]] - p[cd[i - 2]]);
        //     if (t <= 0) {
        //         printf("i=%d, cd=%d,%d,%d, t=%lld\n", i, cd[i - 2], cd[i - 1], cd[i], t);
        //     }
        //     assert(t > 0);
        // }
    } while (nd < N_);
    // printf("nd=%d\n", nd);

    N = N_;
    for (int i = 1; i <= nd; i ++) cu[i] = 0;
    for (int i = 1, j; i <= N; i ++) {
        do j = (rand() << 15 | rand()) % nd + 1;
        while (cu[j]);
        cu[j] = 1;
    }
    for (int i = 1, j = 0; i <= nd; i ++) {
        if (cu[i]) c[++ j] = cd[i];
    }
    for (int i = 1; i <= N; i ++) {
        assert(c[i]);
    }
    
    // c[N + 1] = c[1], c[N + 2] = c[2];
    // for (int i = 1; i <= N; i ++) {
    //     printf("i=%d, c=%d, p=(%d,%d)\n", i, c[i], p[c[i]].x, p[c[i]].y);
    //     if ((p[c[i + 1]] - p[c[i]]) * (p[c[i + 2]] - p[c[i]]) <= 0) {
    //         printf("    error\n");
    //     }
    // }

    FILE *f = fopen("datax.in", "w");
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d %d\n", p[c[i]].x, p[c[i]].y);
    }
    return 0;
}