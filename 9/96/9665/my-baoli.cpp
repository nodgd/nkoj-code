#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}

typedef long long i64;
const int MAX_N = 100000 + 5;
const int MAX_Q = 200000 + 15;

struct Point {
    int x, y;
    Point() : x(0), y(0) {}
    Point(int x_, int y_) : x(x_), y(y_) {}
    int half() const {
        return y > 0 || y == 0 && x < 0;
    }
};
bool operator == (const Point &a, const Point &b) {
    return a.x == b.x && a.y == b.y;
}
bool operator < (const Point &a, const Point &b) {
    return a.x < b.x || a.x == b.x && a.y < b.y;
}
Point operator + (const Point &a, const Point &b) {
    return Point(a.x + b.x, a.y + b.y);
}
Point operator - (const Point &a, const Point &b) {
    return Point(a.x - b.x, a.y - b.y);
}
i64 operator * (const Point &a, const Point &b) {
    return 1ll * a.x * b.y - 1ll * a.y * b.x;
}
i64 operator % (const Point &a, const Point &b) {
    return 1ll * a.x * b.x + 1ll * a.y * b.y;
}

int N, Q;
Point a[MAX_N], q;
int n, c[MAX_N];

i64 cross(int i, int j, int k) {
    return (a[j] - a[i]) * (a[k] - a[i]);
}

int main() {
    N = read_int(), Q = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i].x = read_int(), a[i].y = read_int();
    }
    sort(a + 1, a + 1 + N);
    if (1) {
        n = 0;
        for (int i = 1; i <= N; i ++) {
            if (a[i].x == 0 && a[i].y == 0) continue;
            if (n && a[i].x == a[n].x && a[i].y == a[n].y) continue;
            a[++ n] = a[i];
        }
        N = n;
    }

    for (int k = 1; k <= Q; k ++) {
        q.x = read_int(), q.y = read_int();
        i64 ans = 0;
        for (int ty = -1; ty <= 1; ty += 2) {
            n = 0;
            for (int i = 1; i <= N; i ++) {
                if (a[i] % q <= 0) continue;
                for (; n >= 2 && ty * cross(c[n - 1], c[n], i) >= 0; n --);
                c[++ n] = i;
            }
            i64 s = 0;
            for (int i = 1; i < n; i ++) {
                s += (a[c[i]] * a[c[i + 1]]);
            }
            ans += ty == 1 ? -s : s;
        }
        printf("%lld\n", ans);
    }
    return 0;
}