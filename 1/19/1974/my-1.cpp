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

    const int MAX_N = 1000000 + 5;
    static int N;
    static int ey[MAX_N << 1], ez[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
    static int fi[MAX_N], fs[MAX_N], fo[MAX_N];
    N = read_int();
    for (int i = 2, j = 1; i <= N; i ++) {
        int y = read_int();
        int z = read_int();
        ey[j] = y;
        ez[j] = z;
        enext[j] = elast[i];
        elast[i] = j ++;
        ey[j] = i;
        ez[j] = z;
        enext[j] = elast[y];
        elast[y] = j ++;
    }
    function<void(int, int)> dp1 = [&] (int u, int fa) {
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (v != fa) {
                dp1(v, u);
                if (fi[u] < fi[v] + ez[j]) {
                    fi[u] = fi[v] + ez[j];
                    fs[u] = v;
                }
            }
        }
    };
    function<void(int, int)> dp2 = [&] (int u, int fa) {
        if (!fs[u]) {
            return;
        }
        int s = fs[u], ds = 0;
        fo[s] = fo[u];
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (v != fa && v != s) {
                fo[v] = max(fo[u], fi[u]) + ez[j];
                fo[s] = max(fo[s], fi[v] + ez[j]);
                dp2(v, u);
            } else if (v == s) {
                ds = ez[j];
            }
        }
        fo[s] += ds;
        dp2(s, u);
    };
    dp1(1, 0);
    dp2(1, 0);
    for (int i = 1; i <= N; i ++) {
        printf("%d\n", max(fi[i], fo[i]));
    }
    fprintf(stderr, "clock = %d\n", clock());
    return 0;
}