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

    const int MAX_N = 1000 + 5;
    const int P = 1000000007;
    static int N, M, ans;
    static char op[MAX_N];
    static int c[MAX_N], f[MAX_N][MAX_N], sf[2][MAX_N];
    N = read_int();
    read_string(op + 2);
    c[0] = 1;
    for (int i = 1; i <= N; i ++) {
        for (int j = i; j >= 1; j --) {
            c[j] += c[j - 1];
            c[j] -= c[j] >= P ? P : 0;
        }
    }
    ans = 0;
    for (int M = N; M >= 1; M --) {
        for (int i = N; i >= 1; i --) {
            auto get_sf = [&] (int s, int f[], int sf[]) {
                if (s > N) {
                    for (int j = 1; j <= M; j ++) {
                        sf[j] = 1;
                    }
                } else if (op[s] == '>') {
                    sf[1] = 0;
                    for (int j = 2; j <= M; j ++) {
                        sf[j] = sf[j - 1] + f[j - 1];
                        sf[j] -= sf[j] >= P ? P : 0;
                    }
                } else {
                    sf[M] = 0;
                    for (int j = M - 1; j >= 1; j --) {
                        sf[j] = sf[j + 1] + f[j + 1];
                        sf[j] -= sf[j] >= P ? P : 0;
                    }
                }
            };
            get_sf(i << 1, f[i << 1], sf[0]);
            get_sf(i << 1 | 1, f[i << 1 | 1], sf[1]);
            for (int j = 1; j <= M; j ++) {
                f[i][j] = 1ll * sf[0][j] * sf[1][j] % P;
            }
        }
        int res = 0;
        for (int j = 1; j <= M; j ++) {
            res += f[1][j];
            res -= res >= P ? P : 0;
        }
        res = M - N & 1 ? P - res : res;
        ans = (ans + 1ll * c[N - M] * res) % P;
    }
    printf("%d\n", ans);
    fprintf(stderr, "%d\n", clock());
    return 0;
}