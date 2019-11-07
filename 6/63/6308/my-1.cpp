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
    static int N, M, A, B, Ox, Oy;
    static int a[MAX_N][MAX_N];
    static int sl[MAX_N][MAX_N], sr[MAX_N][MAX_N];
    static int bl[MAX_N][MAX_N], br[MAX_N][MAX_N];
    N = read_int();
    M = read_int();
    A = 0;
    B = 1999999999;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            int x = read_int();
            a[i][j] = x;
            if (A < x) {
                A = x;
                Ox = i;
                Oy = j;
            }
            B = B > x ? x : B;
        }
    }
    for (int i = 1; i <= N; i ++) {
        auto ai = a[i];
        auto sli = sl[i];
        auto sri = sr[i];
        sli[1] = ai[1];
        for (int j = 2; j <= M; j ++) {
            sli[j] = min(sli[j - 1], ai[j]);
        }
        sri[M] = ai[M];
        for (int j = M - 1; j >= 1; j --) {
            sri[j] = min(sri[j + 1], ai[j]);
        }
        auto bli = bl[i];
        auto bri = br[i];
        bli[1] = ai[1];
        for (int j = 2; j <= M; j ++) {
            bli[j] = max(bli[j - 1], ai[j]);
        }
        bri[M] = ai[M];
        for (int j = M - 1; j >= 1; j --) {
            bri[j] = max(bri[j + 1], ai[j]);
        }
    }
    auto check = [&] (int D) {
        bool ok;
        if (sl[Ox][Oy] >= A - D) {
            //[O\]
            ok = true;
            for (int i = N, mm = M; i >= 1; i --) {
                int m = upper_bound(sl[i] + 1, sl[i] + 1 + M, A - D, greater<int>()) - sl[i] - 1;
                m = m > mm ? mm : m;
                if (br[i][m + 1] > B + D) {
                    ok = false;
                    break;
                }
                mm = m;
            }
            if (ok) {
                return true;
            }
            //[O/]
            ok = true;
            for (int i = 1, mm = M; i <= N; i ++) {
                int m = upper_bound(sl[i] + 1, sl[i] + 1 + M, A - D, greater<int>()) - sl[i] - 1;
                m = m > mm ? mm : m;
                if (br[i][m + 1] > B + D) {
                    ok = false;
                    break;
                }
                mm = m;
            }
            if (ok) {
                return true;
            }
        }
        if (sr[Ox][Oy] >= A - D) {
            //[\O]
            ok = true;
            for (int i = 1, mm = 1; i <= N; i ++) {
                int m = lower_bound(sr[i] + 1, sr[i] + 1 + M, A - D) - sr[i];
                m = m < mm ? mm : m;
                if (bl[i][m - 1] > B + D) {
                    ok = false;
                    break;
                }
                mm = m;
            }
            if (ok) {
                return true;
            }
            //[/O]
            ok = true;
            for (int i = N, mm = 1; i >= 1; i --) {
                int m = lower_bound(sr[i] + 1, sr[i] + 1 + M, A - D) - sr[i];
                m = m < mm ? mm : m;
                if (bl[i][m - 1] > B + D) {
                    ok = false;
                    break;
                }
                mm = m;
            }
            if (ok) {
                return true;
            }
        }
        return false;
    };
    int l = 0, r = A;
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