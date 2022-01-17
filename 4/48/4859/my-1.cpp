#include <bits/stdc++.h>

using namespace std;

typedef double f64;
struct Point {
    f64 x, y, z;
    Point() {
        x = y = z = 0; 
    }
    Point(f64 x_, f64 y_, f64 z_) {
        x = x_, y = y_, z = z_;
    }
    void read() {
        scanf("%lf%lf%lf", &x, &y, &z);
    }
    Point operator + (const Point &b) const {
        return Point(x + b.x, y + b.y, z + b.z);
    }
    Point operator - (const Point &b) const {
        return Point(x - b.x, y - b.y, z - b.z);
    }
    Point operator * (f64 b) const {
        return Point(x * b, y * b, z * b);
    }
    Point operator * (const Point &b) const {
        return Point(y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x);
    }
    f64 operator % (const Point &b) const {
        return x * b.x + y * b.y + z * b.z;
    }
    f64 length() const {
        return sqrt((*this) % (*this));
    }
};

const int MAX_N = 100 + 5;
const f64 PI = acos(-1);

int N, F;
Point p[MAX_N], G;
vector<int> f[MAX_N];
f64 V;

int main() {
    scanf("%d%d", &N, &F);
    for (int i = 1; i <= N; i ++) {
        p[i].read();
    }
    for (int i = 1, k, x; i <= F; i ++) {
        scanf("%d", &k);
        for (int j = 1; j <= k; j ++) {
            scanf("%d", &x);
            f[i].push_back(x);
        }
        for (int j = 2; j < k; j ++) {
            int a = f[i][0], b = f[i][j - 1], c = f[i][j];
            Point g = (p[a] + p[b] + p[c]) * 0.25;
            f64 v = (p[a] * p[b]) % p[c];
            V += v;
            G = G + g * v;
        }
    }
    G = G * (1.0 / V);
    for (int i = 1; i <= N; i ++) {
        p[i] = p[i] - G;
    }
    auto get = [] (int a, int b, int c) -> f64 {
        Point n1 = p[a] * p[b], n2 = p[a] * p[c];
        f64 co = (n1 % n2) * (1.0 / (n1.length() * n2.length()));
        return acos(co);
    };
    for (int i = 1; i <= F; i ++) {
        int k = f[i].size();
        f64 res = 0;
        for (int j = 2; j < k; j ++) {
            int a = f[i][0], b = f[i][j - 1], c = f[i][j];
            res += get(a, b, c) + get(b, c, a) + get(c, a, b) - PI;
        }
        res /= PI * 4;
        printf("%.7lf\n", res);
    }
    return 0;
}