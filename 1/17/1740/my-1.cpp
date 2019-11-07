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

    const int MAX_N = 20 + 5;
    const int MAX_2N = 1 << 20 | 5;
    const int P = 1000013;
    static int N, a[MAX_N];
    static int ans, f[MAX_2N], lg[MAX_2N];
    static vector<int> fs[P];
    N = read_int();
    for (int i = 0; i < N; i ++) {
        a[i] = read_int();
    }
    sort(a, a + N);
    for (int S = 1; S < 1 << N; S ++) {
        f[S] = f[S & S - 1] + a[__builtin_ctz(S)];
    }
    for (int S = 2; S < 1 << N; S ++) {
        lg[S] = lg[S >> 1] + 1;
    }
    ans = 0;
    for (int S = 1; S < 1 << N; S ++) {
        fs[f[S] % P].push_back(S);
        if (~f[S] & 1) {
            int hf = f[S] >> 1;
            int sz = fs[hf % P].size();
            if (!sz) {
                continue;
            }
            if (sz <= 100) {
                for (int s: fs[hf % P]) {
                    if (!(s & S ^ s) && f[s] == hf) {
                        ans ++;
                        break;
                    }
                }
            } else {
                bool ok = false;
                function<void(int, int)> dfs = [&] (int i, int sum) {
                    if (sum == hf) {
                        ok = true;
                        return;
                    }
                    if (i < 0) {
                        return;
                    }
                    if (S >> i & 1 && sum + a[i] <= hf) {
                        dfs(i - 1, sum + a[i]);
                    }
                    if (ok) {
                        return;
                    }
                    dfs(i - 1, sum);
                };
                dfs(lg[S] - 1, a[lg[S]]);
                ans += ok;
            }
        }
    }
    printf("%d\n", ans);
    fprintf(stderr, "clock() = %d\n", clock());
    return 0;
}