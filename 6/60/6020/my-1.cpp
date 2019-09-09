#include <bits/stdc++.h>

int main() {
    using namespace std;

    typedef char i8;
    typedef unsigned char u8;
    typedef short i16;
    typedef unsigned short u16;
    typedef int i32;
    typedef unsigned int u32;
    typedef long long i64;
    typedef unsigned long long u64;
    #ifdef __int128_t
        typedef __int128_t i128;
        typedef __uint128_t u128;
    #endif
    typedef float f32;
    typedef double f64;

    static char _R_read_buf[1 << 20];
    char* _R_read_ptr = _R_read_buf;
    char* _R_read_end = _R_read_buf;
    bool _R_read_eof = false;
    auto read_char = [&] () {
        if (_R_read_eof) {
            return '\0';
        }
        if (_R_read_ptr == _R_read_end) {
            _R_read_end = _R_read_buf + fread(_R_read_buf, 1, 1 << 20, stdin);
            _R_read_ptr = _R_read_buf;
        }
        if (_R_read_end == _R_read_buf) {
            _R_read_eof = true;
            return '\0';
        }
        return *_R_read_ptr ++;
    };
    auto read_eof = [&] () {
        char ch = read_char();
        while (!_R_read_end && ch <= ' ') {
            ch = read_char();
        }
        _R_read_ptr -= !_R_read_eof;
        return _R_read_eof;
    };
    auto read_visible_char = [&] () {
        char ch = read_char();
        while (!_R_read_eof && ch <= ' ') {
            ch = read_char();
        }
        return ch;
    };
    auto read_string = [&] (char* s, bool accept_space = false) {
        char ch = read_char();
        while (!_R_read_eof && (ch < ' ' || (ch == ' '  && !accept_space))) {
            ch = read_char();
        }
        if (_R_read_eof) {
            return;
        }
        while (ch > ' ' || (accept_space && ch == ' ')) {
            *s++ = ch;
            ch = read_char();
        }
        *s = 0;
    };
    auto read_int = [&] () {
        int x = 0;
        bool flag = false;
        char ch = read_char();
        while (!_R_read_eof && ch != '-' && (ch < '0' || ch > '9')) {
            ch = read_char();
        }
        if (_R_read_eof) {
            return 0;
        }
        if (ch == '-') {
            flag = true;
            ch = read_char();
        }
        for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
            x = x * 10 + (ch - '0');
        }
        return flag ? -x : x;
    };
    auto read_int64 = [&] () {
        i64 x = 0;
        bool flag = false;
        char ch = read_char();
        while (!_R_read_eof && ch != '-' && (ch < '0' || ch > '9')) {
            ch = read_char();
        }
        if (_R_read_eof) {
            return 0ll;
        }
        if (ch == '-') {
            flag = true;
            ch = read_char();
        }
        for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
            x = x * 10 + (ch - '0');
        }
        return flag ? -x : x;
    };

    const int MAX_N = 1000 + 5;
    static const f64 EPS = 1e-6;
    int T, N;
    struct Point {
        f64 x, y;
        Point(f64 x_ = 0, f64 y_ = 0) : x(x_), y(y_) {}
        Point operator + (const Point &p) {
            return Point(x + p.x, y + p.y);
        }
        Point operator - (const Point &p) {
            return Point(x - p.x, y - p.y);
        }
        Point operator * (f64 v) {
            return Point(x * v, y * v);
        }
        f64 operator * (const Point &p) {
            return x * p.y - y * p.x;
        }
        f64 operator % (const Point &p) {
            return x * p.x + y * p.y;
        }
        bool operator == (const Point &p) {
            return abs(x - p.x) < EPS && abs(y - p.y) < EPS;
        }
        bool operator < (const Point &p) {
            return x < p.x - EPS || (abs(x - p.x) < EPS && y < p.y - EPS);
        }
    };
    static Point a[MAX_N];
    T = read_int();
    while (T --) {
        N = read_int();
        Point o;
        for (int i = 1; i <= N; i ++) {
            a[i].x = read_int();
            a[i].y = read_int();
            o = o + a[i];
        }
        if (N <= 2) {
            printf("-1\n");
            continue;
        }
        o = o * (1.0 / N);
        sort(a + 1, a + 1 + N);
        bool flag = true;
        for (int i = 1; i <= N + 1 - i && flag; i ++) {
            flag = (a[i] + a[N + 1 - i]) * 0.5 == o || a[i] == o;
        }
        if (flag) {
            printf("-1\n");
            continue;
        }
        for (int i = 1; i <= N; i ++) {
            if (!((a[i] + a[N + 1 - i]) * 0.5 == o || a[i] == o)) {
                swap(a[1], a[i]);
                break;
            }
        }
        auto check = [&] (Point u, Point v) {
            static f64 b[MAX_N];
            for (int i = 1; i <= N; i ++) {
                b[i] = (a[i] - u) * (v - u);
            }
            sort(b + 1, b + 1 + N);
            flag = true;
            for (int i = 1, j = N; i <= j && flag; i ++, j --) {
                flag = abs(b[i] + b[j]) < EPS;
            }
            return flag;
        };
        set<f64> ans_k;
        for (int i = 1; i <= N; i ++) {
            Point u = (a[1] + a[i]) * 0.5;
            if (u == o) {
                continue;
            }
            if (check(o, u)) {
                u = u - o;
                f64 k = abs(u.x) < EPS ? 1e100 : u.y / u.x;
                auto it = ans_k.lower_bound(k - EPS);
                if (it == ans_k.end() || *it > k + EPS) {
                    ans_k.insert(k);
                }
            }
        }
        printf("%u\n", ans_k.size());
    }
    return 0;
}