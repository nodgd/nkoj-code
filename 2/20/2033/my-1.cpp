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

    const int MAX_N = 100000 + 5;
    static int N, Y;
    static int yr[MAX_N], ynext[MAX_N], ylast[MAX_N], c[MAX_N];
    static pair<int,int> a[MAX_N];
    static i64 ans;
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i].first = read_int();
        a[i].second = read_int();
    }
    sort(a + 1, a + 1 + N);
    for (int i = 1; i <= N; i ++) {
        yr[i] = a[i].second;
    }
    sort(yr + 1, yr + 1 + N);
    Y = unique(yr + 1, yr + 1 + N) - yr - 1;
    for (int i = 1; i <= N; i ++) {
        a[i].second = lower_bound(yr + 1, yr + 1 + Y, a[i].second) - yr;
    }
    for (int i = N; i >= 1; i --) {
        ynext[i] = ylast[a[i].second];
        ylast[a[i].second] = i;
    }
    ans = N;
    for (int i = 1; i <= N; i ++) {
        if (i > 1 && a[i].first == a[i - 1].first) {
            for (int j = a[i].second - 1; j >= 1; j -= j & -j) {
                ans += c[j];
            }
            for (int j = a[i - 1].second; j >= 1; j -= j & -j) {
                ans -= c[j];
            }
        }
        if (ynext[i] && ylast[a[i].second] == i) {
            for (int j = a[i].second; j <= N; j += j & -j) {
                c[j] ++;
            }
        } else if (!ynext[i] && ylast[a[i].second] != i) {
            for (int j = a[i].second; j <= N; j += j & -j) {
                c[j] --;
            }
        }
    }
    printf("%lld\n", ans);
    return 0;
}