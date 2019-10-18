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

    const int MAX_N = 1000000 + 5;
    const int P = 1000000007;
    static int N, A, F;
    static int a[MAX_N], ar[MAX_N];
    static int fv[MAX_N], f[MAX_N];
    static int gi[MAX_N], g[MAX_N];
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        ar[i] = a[i];
    }
    sort(ar + 1, ar + 1 + N);
    A = unique(ar + 1, ar + 1 + N) - ar - 1;
    for (int i = 1; i <= N; i ++) {
        a[i] = lower_bound(ar + 1, ar + 1 + A, a[i]) - ar;
    }
    N ++;
    fv[0] = -(A + 1);
    F = 1;
    for (int i = 1; i <= N; i ++) {
        f[i] = lower_bound(fv, fv + F, -a[i]) - fv;
        F == f[i] ? F ++ : 0;
        fv[f[i]] = -a[i];
        gi[i] = i;
        g[i] = f[i] == 1 ? 1 : 0;
    }
    sort(gi + 1, gi + 1 + N, [&] (int i, int j) {
        return f[i] < f[j] || (f[i] == f[j] && i < j);
    });
    for (int x = 2, i = 1, j = 1; x <= F; x ++) {
        for (; i <= N && f[gi[i]] < x; i ++);
        for (; j <= N && f[gi[j]] < x - 1; j ++);
        deque<int> q;
        for (int sg = 0; i <= N && f[gi[i]] == x; i ++) {
            for (; j <= N && f[gi[j]] == x - 1 && gi[j] < gi[i]; j ++) {
                while (q.size() && a[q.back()] == a[gi[j]]) {
                    sg -= g[q.back()];
                    sg += sg < 0 ? P : 0;
                    q.pop_back();
                }
                q.push_back(gi[j]);
                sg += g[q.back()];
                sg -= sg >= P ? P : 0;
            }
            while (q.size() && a[q.front()] <= a[gi[i]]) {
                sg -= g[q.front()];
                sg += sg < 0 ? P : 0;
                q.pop_front();
            }
            g[gi[i]] = sg;
        }
    }
    printf("%d %d\n", f[N] - 1, g[N]);
    return 0;
}