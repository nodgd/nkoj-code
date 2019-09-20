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
    const int MAX_NTT = 524288 + 5;
    const int P = 998244353;
    const int g = 3;
    static int N, M, T;
    static int ar[MAX_N], ac[MAX_N], ax[MAX_N << 1];
    static int rev[MAX_NTT], ta[MAX_NTT], tb[MAX_NTT], tw[MAX_NTT];
    N = read_int();
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        int ty = read_int();
        int pos = read_int();
        int col = read_int();
        if (ty == 1) {
            ar[pos] |= col + 1;
        } else if (ty == 2) {
            ac[pos] |= col + 1;
        } else {
            ax[pos] |= col + 1;
        }
    }
    for (T = 1; T < N * 3; T <<= 1);
    for (int i = 0; i < T; i ++) {
        rev[i] = rev[i >> 1] >> 1 | (i & 1 ? T >> 1 : 0);
    }
    auto power_mod = [] (int a, int b) {
        int c = 1;
        while (b) {
            c = b & 1 ? 1ll * a * c % P : c;
            a = 1ll * a * a % P;
            b >>= 1;
        }
        return c;
    };
    auto ntt = [&] (int a[], int n, int ty) {
        for (int i = 0; i < n; i ++) {
            if (i < rev[i]) {
                swap(a[i], a[rev[i]]);
            }
        }
        tw[0] = 1;
        for (int m = 1; m < n; m <<= 1) {
            int w = power_mod(g, P - 1 + ty * (P - 1) / (m + m));
            for (int i = 1; i < m; i ++) {
                tw[i] = 1ll * tw[i - 1] * w % P;
            }
            for (int k = 0; k < n; k += m << 1) {
                for (int i = k; i < k + m; i ++) {
                    int t0 = a[i];
                    int t1 = 1ll * a[i + m] * tw[i - k] % P;
                    a[i] = t0 + t1;
                    a[i] -= a[i] >= P ? P : 0;
                    a[i + m] = t0 - t1;
                    a[i + m] += a[i + m] < 0 ? P : 0;
                }
            }
        }
        if (ty == -1) {
            int t = power_mod(n, P - 2);
            for (int i = 0; i < n; i ++) {
                a[i] = 1ll * a[i] * t % P;
            }
        }
    };
    auto solve = [&] (int color_set) {
        for (int i = 0; i < T; i ++) {
            ta[i] = 1 <= i && i <= N ? color_set >> ac[i] & 1 : 0;
            tb[i] = i <= N + N - 2 ? color_set >> ax[N + N - i] & 1 : 0;
        }
        ntt(ta, T, 1);
        ntt(tb, T, 1);
        for (int i = 0; i < T; i ++) {
            ta[i] = 1ll * ta[i] * tb[i] % P;
        }
        ntt(ta, T, -1);
        i64 ans = 0;
        for (int i = 1; i <= N; i ++) {
            ans += 1ll * (color_set >> ar[i] & 1) * ta[N + N - i];
        }
        return ans;
    };
    i64 ans[4] = {solve(1), solve(3), solve(5), 1ll * N * N};
    ans[1] -= ans[0];
    ans[3] -= ans[1] + ans[2];
    ans[2] -= ans[0];
    for (int i = 0; i < 4; i ++) {
        printf("%lld%c", ans[i], i < 3 ? ' ' : '\n');
    }
    return 0;
}