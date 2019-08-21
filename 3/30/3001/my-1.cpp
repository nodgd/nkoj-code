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

    const int N = 16;
    const i64 INF64 = 3999999999999999999ll;
    static i64 a[16], sum, s[4], ans = INF64;
    static int used[16];
    for (int i = 0; i < N; i ++) {
        a[i] = read_int64();
        sum += a[i];
    }
    function<void(int, int)> dfs = [&] (int i, int j0) {
        if (i == 8 && abs(s[0] - s[1]) >= ans) {
            return;
        } else if (i == 12) {
            s[3] = sum - s[0] - s[1] - s[2];
            i64 t = max(max(max(s[0], s[1]), s[2]), s[3]) - min(min(min(s[0], s[1]), s[2]), s[3]);
            ans = ans > t ? t : ans;
            return;
        }
        if (!(i & 3)) {
            int j;
            for (j = 0; used[j]; j ++);
            used[j] = 1;
            s[i >> 2] += a[j];
            dfs(i + 1, j);
            s[i >> 2] -= a[j];
            used[j] = 0;
        } else {
            for (int j = j0 + 1; j < N; j ++) {
                if (!used[j]) {
                    used[j] = 1;
                    s[i >> 2] += a[j];
                    dfs(i + 1, j);
                    s[i >> 2] -= a[j];
                    used[j] = 0;
                }
            }
        }
    };
    dfs(0, 0);
    printf("%lld\n", ans);
    return 0;
}