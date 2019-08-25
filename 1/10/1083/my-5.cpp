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

    const int MAX_N = 20 * 2 + 5;
    int n, N;
    static char a[MAX_N], b[MAX_N];
    static int op[MAX_N];
    bool ans = false;
    n = read_int();
    N = n * 2 + 2;
    for (int i = 1; i <= n; i ++) {
        a[i] = 'O';
        a[i + n] = '*';
    }
    a[N - 1] = '_';
    a[N] = '_';
    for (int i = 1; i <= n; i ++) {
        b[i * 2 + 1] = 'O';
        b[i * 2 + 2] = '*';
    }
    b[1] = '_';
    b[2] = '_';
    function<void(int, int)> dfs = [&] (int i, int p) {
        if (i == n + 1) {
            ans = strncmp(a + 1, b + 1, N) == 0;
            return;
        }
        {
            int t = 0;
            for (int j = 1; j <= N; j ++) {
                t += a[j] != b[j];
            }
            t = t >= 4 ? (t - 1) >> 1 : t >= 1 ? 2 : 0;
            if (n + 1 - i < t) {
                return;
            }
        }
        for (int q = 1; q < N; q ++) {
            if ((q < p - 2 || q > p + 2) && (a[q] == b[p]) + (a[q + 1] == b[p + 1]) == 2) {
                swap(a[q], a[p]);
                swap(a[q + 1], a[p + 1]);
                op[i] = q;
                dfs(i + 1, q);
                if (ans) {
                    return;
                }
                op[i] = 0;
                swap(a[q], a[p]);
                swap(a[q + 1], a[p + 1]);
            }
        }
        for (int q = 1; q < N; q ++) {
            if ((q < p - 2 || q > p + 2) && (a[q] == b[p]) + (a[q + 1] == b[p + 1]) < 2) {
                swap(a[q], a[p]);
                swap(a[q + 1], a[p + 1]);
                op[i] = q;
                dfs(i + 1, q);
                if (ans) {
                    return;
                }
                op[i] = 0;
                swap(a[q], a[p]);
                swap(a[q + 1], a[p + 1]);
            }
        }
    };
    dfs(0, N - 1);
    for (int i = 1; i <= n; i ++) {
        a[i] = 'O';
        a[i + n] = '*';
    }
    a[N - 1] = '_';
    a[N] = '_';
    a[N + 1] = 0;
    for (int i = 0, p = N - 1; i <= n + 1; i ++) {
        printf("step %d:%s\n", i, a + 1);
        if (i <= n) {
            int q = op[i];
            swap(a[q], a[p]);
            swap(a[q + 1], a[p + 1]);
            p = q;
        }
    }
    return 0;
}