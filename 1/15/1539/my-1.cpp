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
    static char* _R_read_ptr = _R_read_buf;
    static char* _R_read_end = _R_read_buf;
    static bool _R_read_eof = false;
    static auto read_char = [&] () {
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
    static auto read_eof = [&] () {
        char ch = read_char();
        while (!_R_read_end && ch <= ' ') {
            ch = read_char();
        }
        _R_read_ptr -= !_R_read_eof;
        return _R_read_eof;
    };
    static auto read_visible_char = [&] () {
        char ch = read_char();
        while (!_R_read_eof && ch <= ' ') {
            ch = read_char();
        }
        return ch;
    };
    static auto read_string = [&] (char* s, bool accept_space = false) {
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
    static auto read_int = [&] () {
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
    static auto read_int64 = [&] () {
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

    const int MAX_N = 50000 + 5;
    static int N;
    static pair<int,int> a[MAX_N];
    static i64 f[MAX_N];
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i].first = read_int();
        a[i].second = read_int();
    }
    sort(a + 1, a + 1 + N);
    for (int i = N, last_y = 0; i >= 1; i --) {
        if (a[i].second > last_y) {
            last_y = a[i].second;
        } else {
            a[i].second = last_y;
        }
    }
    deque<int> q;
    q.push_back(0);
    for (int i = 1; i <= N; i ++) {
        auto ff = [&] (int j) {
            return f[j] + 1ll * a[i].first * a[j + 1].second;
        };
        auto cross = [&] (int j1, int j2, int j3) {
            i64 t = (a[j2 + 1].second - a[j1 + 1].second) * (f[j3] - f[j1]) - (a[j3 + 1].second - a[j1 + 1].second) * (f[j2] - f[j1]);
            return t > 0 ? 1 : t < 0 ? -1 : 0;
        };
        while (q.size() >= 2 && ff(q[0]) >= ff(q[1])) {
            q.pop_front();
        }
        f[i] = ff(q.front());
        while (q.size() >= 2 && cross(q[q.size() - 2], q.back(), i) >= 0) {
            q.pop_back();
        }
        q.push_back(i);
    }
    printf("%lld\n", f[N]);
    return 0;
}