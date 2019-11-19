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

    const int MAX_N = 200000 + 5;
    const int MAX_NTT = 1 << 20 | 5;
    const int P = 998244353, g = 3;
    static int N, Q, M, MM;
    static char a[MAX_N];
    static int s[MAX_N], b[MAX_NTT], c[MAX_NTT], rev[MAX_NTT], w[MAX_NTT];
    N = read_int();
    read_string(a + 1);
    for (int i = 1; i <= N; i ++) {
        s[i] = s[i - 1] + (a[i] == 'Z') + 1;
    }
    M = s[N];
    for (int i = 0; i <= N; i ++) {
        b[s[i]] = 1;
    }
    for (MM = 1; MM >> 1 <= M; MM <<= 1);
    for (int i = M; i >= 0; i --) {
        c[i] = b[M - i];
    }
    for (int i = 0; i < MM; i ++) {
        rev[i] = 0;
        for (int m = 1, k = i; m < MM; m <<= 1, k >>= 1) {
            rev[i] = rev[i] << 1 | k & 1;
        }
        printf("rev[%d]=%d\n", i, rev[i]);
    }
    auto power_mod = [&] (int a, int b) {
        int c = 1;
        while (b) {
            if (b & 1) {
                c = 1ll * c * a % P;
            }
            a = 1ll * a * a % P;
            b >>= 1;
        }
        return c;
    };
    auto ntt = [&] (int A[], int n, int ty) {
        for (int i = 0; i < n; i ++) {
            if (i < rev[i]) {
                swap(A[i], A[rev[i]]);
            }
        }
        w[0] = 1;
        for (int m = 1; m < n; m <<= 1) {
            int w0 = power_mod(g, P - 1 + ty * (P - 1) / m);
            for (int i = 1; i < m; i ++) {
                w[i] = 1ll * w[i - 1] * w0 % P;
            }
            for (int k = 0; k < n; k += m << 1) {
                for (int i = k; i < k + m; i ++) {
                    int t0 = A[i];
                    int t1 = 1ll * A[i + m] * w[i - k] % P;
                    A[i] = t0 + t1;
                    A[i] -= A[i] >= P ? P : 0;
                    A[i + m] = t0 - t1;
                    A[i + m] += A[i + m] < 0 ? P : 0;
                }
            }
        }
        if (ty == -1) {
            int tmp = power_mod(n, P - 2);
            for (int i = 0; i < n; i ++) {
                A[i] = 1ll * A[i] * tmp % P;
            }
        }
    };
    for (int i = 0; i < MM; i ++) {
        printf("%d", b[i]);
    }
    printf("\n");
    for (int i = 0; i < MM; i ++) {
        printf("%d", c[i]);
    }
    printf("\n");
    ntt(b, MM, 1);
    for (int i = 0; i < MM; i ++) {
        printf("%d ", b[i]);
    }
    printf("\n");
    ntt(c, MM, 1);
    for (int i = 0; i < MM; i ++) {
        b[i] = 1ll * b[i] * c[i] % P;
    }
    ntt(b, MM, -1);
    for (int i = 0; i < MM; i ++) {
        printf("%d", b[i]);
    }
    printf("\n");
    Q = read_int();
    for (int i = 1; i <= Q; i ++) {
        int x = read_int();
        if (b[M + x]) {
            printf("happy helang\n");
        } else {
            printf("poor isaacus\n");
        }
    }
    return 0;
}