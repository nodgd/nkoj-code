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

    const int MAX_N = 3000 + 5;
    const int INF32 = 999999999;
    static int N, M, K;
    static i64 A, B, C, T;
    static int s[MAX_N], r[MAX_N][MAX_N], rn[MAX_N];
    static int v[MAX_N];
    N = read_int();
    M = read_int();
    K = read_int();
    A = read_int64();
    B = read_int64();
    C = read_int64();
    T = read_int64();
    for (int i = 1; i <= M; i ++) {
        s[i] = read_int();
    }
    for (int i = 1; i < M; i ++) {
        if (T - (s[i] - 1) * B < 0) {
            break;
        }
        int n = 0;
        i64 x = s[i];
        for (int j = 0; j <= K - M && x < s[i + 1]; j ++) {
            i64 t = T - (s[i] - 1) * B - (x - s[i]) * C;
            if (t < 0) {
                break;
            }
            i64 nx = min(x + t / A, s[i + 1] - 1ll);
            r[i][n ++] = nx - s[i] + 1;
            x = nx + 1;
        }
        rn[i] = max(0, n - 1);
    }
    if (T - (s[M] - 1) * B >= 0) {
        r[M][0] = 1;
        rn[M] = 0;
    }
    int ans = 0;
    for (int i = 1; i <= M; i ++) {
        ans += r[i][0];
        v[i] = 0;
    }
    for (int k = 1; k <= K - M; k ++) {
        int t = -1, I = -1;
        for (int i = 1; i <= M; i ++) {
            if (v[i] < rn[i] && t < r[i][v[i] + 1] - r[i][v[i]]) {
                t = r[i][v[i] + 1] - r[i][v[i]];
                I = i;
            }
        }
        if (I >= 1) {
            ans += r[I][v[I] + 1] - r[I][v[I]];
            v[I] ++;
        }
    }
    printf("%d\n", ans - 1);
    return 0;
}