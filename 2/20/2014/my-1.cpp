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

    const int MAX_N = 10000 + 5;
    static int N, M;
    static int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
    static int a[MAX_N], f[MAX_N][3], g[MAX_N][3], ans;
    N = read_int();
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        a[i] = read_int();
    }
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        ey[j] = y;
        enext[j] = elast[x];
        elast[x] = j ++;
        ey[j] = x;
        enext[j] = elast[y];
        elast[y] = j ++;
    }
    function<void(int, int)> dp1 = [&] (int u, int fa) {
        if (u <= M) {
            f[u][a[u]] = 0;
            f[u][a[u] ^ 1] = 1;
            f[u][2] = 1;
            return;
        }
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (v != fa) {
                dp1(v, u);
                f[u][0] += min(f[v][0], f[v][2]);
                f[u][1] += min(f[v][1], f[v][2]);
            }
        }
        f[u][2] = min(f[u][0], f[u][1]) + 1;
    };
    function<void(int, int)> dp2 = [&] (int u, int fa) {
        int sf2 = 0;
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (v != fa) {
                g[v][0] = f[u][0] - min(f[v][0], f[v][2]) + min(g[u][0], g[u][2]);
                g[v][1] = f[u][1] - min(f[v][1], f[v][2]) + min(g[u][1], g[u][2]);
                g[v][2] = min(g[v][0], g[v][1]) + 1;
                sf2 += f[v][2];
                dp2(v, u);
            }
        }
        ans = min(ans, f[u][0] + g[u][0] + 1);
        ans = min(ans, f[u][1] + g[u][1] + 1);
        ans = min(ans, sf2 + g[u][2] + (u <= M));
    };
    ans = 999999999;
    dp1(N, 0);
    dp2(N, 0);
    printf("%d\n", ans);
    return 0;
}