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
    const int B = 29;
    const int K = 2;
    const int P[K] = {1000000009, 1000000007};
    static int N, M;
    static char s[MAX_N];
    static int hbm[K], hv[MAX_N][K];
    struct Item {
        int v[K];
        inline bool operator < (const Item &b) const {
            for (int j = 0; j < K; j ++) {
                if (v[j] != b.v[j]) {
                    return v[j] < b.v[j];
                }
            }
            return false;
        }
        inline bool operator == (const Item &b) const {
            for (int j = 0; j < K; j ++) {
                if (v[j] != b.v[j]) {
                    return false;
                }
            }
            return true;
        }
    };
    static Item a[MAX_N];
    N = read_int();
    M = read_int();
    read_string(s + 1);
    for (int j = 0; j < K; j ++) {
        hbm[j] = 1;
    }
    for (int i = 1; i <= M; i ++) {
        for (int j = 0; j < K; j ++) {
            hbm[j] = 1ll * hbm[j] * B % P[j];
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 0; j < K; j ++) {
            hv[i][j] = (1ll * hv[i - 1][j] * B + (s[i] - 'a' + 1)) % P[j];
        }
    }
    for (int i = M; i <= N; i ++) {
        for (int j = 0; j < K; j ++) {
            int tmp = (hv[i][j] - 1ll * hv[i - M][j] * hbm[j]) % P[j];
            tmp += tmp < 0 ? P[j] : 0;
            a[i].v[j] = tmp;
        }
    }
    sort(a + M, a + 1 + N);
    int ans = N - M + 1;
    for (int i = M + 1; i <= N; i ++) {
        ans -= a[i] == a[i - 1];
    }
    printf("%d\n", ans);
    return 0;
}