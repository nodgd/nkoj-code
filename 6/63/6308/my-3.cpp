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
    static int N, M, Amax, Amin;
    static int a[MAX_N][MAX_N];
    static int sl[MAX_N][MAX_N], sln[MAX_N];
    static int sr[MAX_N][MAX_N], srn[MAX_N];
    static int bl[MAX_N][MAX_N], bln[MAX_N];
    static int br[MAX_N][MAX_N], brn[MAX_N];
    static int cl[MAX_N], cr[MAX_N], c[MAX_N];
    N = read_int();
    M = read_int();
    Amax = 0;
    Amin = 1999999999;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            int x = read_int();
            Amax = Amax < x ? x : Amax;
            Amin = Amin > x ? x : Amin;
            a[i][j] = x;
        }
    }
    for (int i = 1; i <= N; i ++) {
        auto ai = a[i];
        if (1) {
            auto f = sl[i];
            int n = 0;
            f[0] = 0;
            for (int j = 1; j <= M; j ++) {
                for (; n > 0 && ai[f[n]] >= ai[j]; n --);
                f[++ n] = j;
            }
            sln[i] = n;
        }
        if (1) {
            auto f = sr[i];
            int n = 0;
            f[0] = M + 1;
            for (int j = M; j >= 1; j --) {
                for (; n > 0 && ai[f[n]] >= ai[j]; n --);
                f[++ n] = j;
            }
            srn[i] = n;
        }
        if (1) {
            auto f = bl[i];
            int n = 0;
            f[0] = 0;
            for (int j = 1; j <= M; j ++) {
                for (; n > 0 && ai[f[n]] <= ai[j]; n --);
                f[++ n] = j;
            }
            bln[i] = n;
        }
        if (1) {
            auto f = br[i];
            int n = 0;
            f[0] = M + 1;
            for (int j = M; j >= 1; j --) {
                for (; n > 0 && ai[f[n]] <= ai[j]; n --);
                f[++ n] = j;
            }
            brn[i] = n;
        }
    }
    auto check = [&] (int D) {
        auto check_lu = [&] () {
            c[0] = 0;
            for (int i = 1; i <= N; i ++) {
                c[i] = max(c[i - 1], cr[i]);
            }
            for (int i = N, t = M + 1; i >= 1; i --) {
                t = min(t, cl[i]);
                if (t <= c[i]) {
                    return false;
                }
            }
            return true;
        };
        auto check_ru = [&] () {
            c[0] = M + 1;
            for (int i = 1; i <= N; i ++) {
                c[i] = min(c[i - 1], cl[i]);
            }
            for (int i = N, t = 0; i >= 1; i --) {
                t = max(t, cr[i]);
                if (c[i] <= t) {
                    return false;
                }
            }
            return true;
        };
        auto check_sb = [&] () {
            for (int i = 1; i <= N; i ++) {
                auto ai = a[i];
                ai[0] = Amin + D;
                int p = lower_bound(br[i] + 1, br[i] + 1 + brn[i], 0, [&] (int j, int k) {
                    return ai[j] > ai[k];
                }) - br[i];
                cl[i] = br[i][p - 1];
                ai[0] = Amax - D;
                int q = lower_bound(sl[i] + 1, sl[i] + 1 + sln[i], 0, [&] (int j, int k) {
                    return ai[j] < ai[k];
                }) - sl[i];
                cr[i] = sl[i][q - 1];
            }
            return check_lu() || check_ru();
        };
        auto check_bs = [&] () {
            for (int i = 1; i <= N; i ++) {
                auto ai = a[i];
                ai[0] = Amax - D;
                int p = lower_bound(sr[i] + 1, sr[i] + 1 + srn[i], 0, [&] (int j, int k) {
                    return ai[j] < ai[k];
                }) - sr[i];
                cl[i] = sr[i][p - 1];
                ai[0] = Amin + D;
                int q = lower_bound(bl[i] + 1, bl[i] + 1 + bln[i], 0, [&] (int j, int k) {
                    return ai[j] > ai[k];
                }) - bl[i];
                cr[i] = bl[i][q - 1];
            }
            return check_lu() || check_ru();
        };
        return check_bs() || check_sb();
    };
    int l = 0, r = Amax - Amin;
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