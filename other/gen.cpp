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

    static auto gcd = [&] (i64 a, i64 b) {
        if (!a && !b) {
            return 0ll;
        }
        while (b) {
            i64 t = a % b;
            a = b;
            b = t;
        }
        return a;
    };

    struct V2d {
        i64 x, y;
        V2d(i64 x_ = 0, i64 y_ = 0) : x(x_), y(y_) {}
        V2d(const V2d &v) : x(v.x), y(v.y) {}
        virtual ~V2d() {}
        
        V2d operator + (const V2d &v) const { return V2d(x + v.x, y + v.y); }
        V2d operator - (const V2d &v) const { return V2d(x - v.x, y - v.y); }
        V2d operator * (const i64 &v) const { return V2d(x * v, y * v); }
        V2d operator / (const i64 &v) const { return V2d(x / v, y / v); }
        const V2d & operator += (const V2d &v) { x += v.x; y += v.y; return *this; }
        const V2d & operator -= (const V2d &v) { x -= v.x; y -= v.y; return *this; }
        const V2d & operator *= (const i64 &v) { x *= v; y *= v; return *this; }
        const V2d & operator /= (const i64 &v) { x /= v; y /= v; return *this; }
        i64 operator * (const V2d &v) const { return x * v.y - y * v.x; }
        i64 operator % (const V2d &v) const { return x * v.x + y * v.y; }
        bool operator == (const V2d &v) const { return x == v.x && y == v.y; }
        bool operator != (const V2d &v) const { return x != v.x || y != v.y; }
        bool operator < (const V2d &v) const { return x < v.x || (x == v.x && y < v.y); }

        void self_gcd() {
            i64 d = gcd(x, y);
            if (d) {
                x /= d;
                y /= d;
                if (x < 0 || (x == 0 && y < 0)) {
                    x = -x;
                    y = -y;
                }
            }
        }
    };

    const int MAX_N = 100000 + 5;
    static V2d a[MAX_N];
    static set<V2d> as;
    static set<V2d> ks[MAX_N];

    int N = 10;
    int MX = 10;
    int MY = 10;
    int R = 1000;
    for (int i = 1; i <= N; i ++) {
        int r;
        for (r = 1; r < R; r ++) {
            a[i].x = rand() % (MX + 1);
            a[i].y = rand() % (MY + 1);
            if (as.find(a[i]) != as.end()) {
                continue;
            }
            bool ok = true;
            for (int j = 1; j < i; j ++) {
                V2d k = a[i] - a[j];
                k.self_gcd();
                if (ks[j].find(k) != ks[j].end()) {
                    ok = false;
                    break;
                }
            }
            if (!ok) {
                continue;
            }
            as.insert(a[i]);
            for (int j = 1; j < i; j ++) {
                V2d k = a[i] - a[j];
                k.self_gcd();
                ks[j].insert(k);
            }
            break;
        }
        if (r >= R) {
            printf("i = %d, Fail to create N = %d Points!\n", i, N);
            return 0;
        }
    }
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        printf("%lld %lld\n", a[i].x, a[i].y);
    }
    return 0;
}