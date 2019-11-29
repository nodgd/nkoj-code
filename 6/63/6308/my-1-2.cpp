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

    const int MAX_N = 2000 + 5;
    static int N, M, A, B;
    static int Ax, Ay, Bx, By;
    static int a[MAX_N], c[MAX_N];
    static int sl[MAX_N][MAX_N], sr[MAX_N][MAX_N];
    static int bl[MAX_N][MAX_N], br[MAX_N][MAX_N];
    N = read_int();
    M = read_int();
    A = 0;
    B = 1999999999;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            int x = read_int();
            if (A < x) {
                A = x;
                Ax = i;
                Ay = j;
            }
            if (B > x) {
                B = x;
                Bx = i;
                By = j;
            }
            a[j] = x;
        }
        auto sli = sl[i];
        sli[1] = a[1];
        for (int j = 2; j <= M; j ++) {
            sli[j] = min(sli[j - 1], a[j]);
        }
        auto sri = sr[i];
        sri[M] = a[M];
        for (int j = M - 1; j >= 1; j --) {
            sri[j] = min(sri[j + 1], a[j]);
        }
        auto bli = bl[i];
        bli[1] = a[1];
        for (int j = 2; j <= M; j ++) {
            bli[j] = max(bli[j - 1], a[j]);
        }
        auto bri = br[i];
        bri[M] = a[M];
        for (int j = M - 1; j >= 1; j --) {
            bri[j] = max(bri[j + 1], a[j]);
        }
    }
    auto check = [&] (int D) {
        return [&] () {
            if (sr[Ax][Ay] < A - D || bl[Bx][By] > B + D) {
                return false;
            }
            for (int i = 1; i <= N; i ++) {
                c[i] = upper_bound(bl[i] + 1, bl[i] + 1 + M, B + D) - bl[i];
                if (c[i] <= M && sr[i][c[i]] < A - D) {
                    return false;
                }
            }
            return [&] () {
                for (int i = N, t = M + 1; i >= 1; i --) {
                    t = t > c[i] ? c[i] : t;
                    if (t <= M && sr[i][t] < A - D) {
                        return false;
                    }
                }
                return true;
            } () || [&] () {
                for (int i = 1, t = M + 1; i <= N; i ++) {
                    t = t > c[i] ? c[i] : t;
                    if (t <= M && sr[i][t] < A - D) {
                        return false;
                    }
                }
                return true;
            } ();
        } () || [&] () {
            if (sl[Ax][Ay] < A - D || br[Bx][By] > B + D) {
                return false;
            }
            for (int i = 1; i <= N; i ++) {
                c[i] = upper_bound(sl[i] + 1, sl[i] + 1 + M, A - D, greater<int>()) - sl[i];
                if (c[i] <= M && br[i][c[i]] > B + D) {
                    return false;
                }
            }
            return [&] () {
                for (int i = N, t = M + 1; i >= 1; i --) {
                    t = t > c[i] ? c[i] : t;
                    if (t <= M && br[i][t] > B + D) {
                        return false;
                    }
                }
                return true;
            } () || [&] () {
                for (int i = 1, t = M + 1; i <= N; i ++) {
                    t = t > c[i] ? c[i] : t;
                    if (t <= M && br[i][t] > B + D) {
                        return false;
                    }
                }
                return true;
            } ();
        } ();
    };
    int l = 0, r = A - B;
    while (l < r) {
        int m = l + r >> 1;
        if (check(m)) {
            r = m;
        } else {
            l = m + 1;
        }
    }
    printf("%d\n", l);
    return 0;
}