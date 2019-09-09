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
    int T, N;
    struct Point {
        i64 x, y;
        Point(i64 x_ = 0, i64 y_ = 0) : x(x_), y(y_) {}
        Point operator + (const Point &p) const {
            return Point(x + p.x, y + p.y);
        }
        Point operator - (const Point &p) const {
            return Point(x - p.x, y - p.y);
        }
        Point operator * (i64 v) const {
            return Point(x * v, y * v);
        }
        i64 operator * (const Point &p) const {
            return x * p.y - y * p.x;
        }
        i64 operator % (const Point &p) const {
            return x * p.x + y * p.y;
        }
        bool operator == (const Point &p) const {
            return x == p.x && y == p.y;
        }
        bool operator != (const Point &p) const {
            return x != p.x || y != p.y;
        }
        bool operator < (const Point &p) const {
            return x < p.x || (x == p.x && y < p.y);
        }
    };
    static Point a[MAX_N], b[MAX_N];
    T = read_int();
    while (T --) {
        N = read_int();
        Point O;
        for (int i = 1; i <= N; i ++) {
            a[i].x = read_int();
            a[i].y = read_int();
            O = O + a[i];
        }
        sort(a + 1, a + 1 + N);
        int n = 0;
        for (int i = 1; i <= N; i ++) {
            if (!((a[i] + a[N + 1 - i]) * N == O * 2 || a[i] * N == O)) {
                b[++ n] = a[i];
            }
        }
        if (n <= 2) {
            printf("-1\n");
            continue;
        }
        O.x = O.y = 0;
        for (int i = 1; i <= n; i ++) {
            O = O + b[i];
        }
        set<Point> ans_k;
        for (int i = 1; i <= n; i ++) {
            static i64 c[MAX_N];
            Point M = b[1] + b[i];
            Point k = O * 2 - M * n;
            auto gcd = [&] (i64 a, i64 b) {
                while (b) {
                    i64 t = a % b;
                    a = b;
                    b = t;
                }
                return a;
            };
            i64 g = gcd(k.x, k.y);
            k.x /= g;
            k.y /= g;
            if (k.x < 0 || (k.x == 0 && k.y < 0)) {
                k.x = -k.x;
                k.y = -k.y;
            }
            if (ans_k.find(k) != ans_k.end()) {
                continue;
            }
            for (int j = 1; j <= n; j ++) {
                c[j] = (b[j] * 2 - M) * (O * 2 - M * n);
            }
            sort(c + 1, c + 1 + n);
            bool flag = true;
            for (int i = 1; i <= n + 1 - i && flag; i ++) {
                flag = c[i] + c[n + 1 - i] == 0;
            }
            if (flag) {
                ans_k.insert(k);
            }
        }
        printf("%u\n", ans_k.size());
    }
    return 0;
}