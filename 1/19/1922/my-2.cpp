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

    const int MAX_N = 2000000 + 5;
    const int MAX_M = 1000000 + 5;
    const int MAX_A = 3000000 + 5;
    static int N, M, A;
    static int a[MAX_N], ar[MAX_A];
    static int qk[MAX_M], qx[MAX_M];
    static int c[MAX_A];
    static char b[MAX_A];
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        ar[i] = a[i];
    }
    A = N;
    for (int i = 1; i <= M; i ++) {
        qk[i] = read_int();
        qx[i] = read_int();
        if (qk[i] == 1) {
            ar[++ A] = qx[i];
        }
    }
    sort(ar + 1, ar + 1 + A);
    A = unique(ar + 1, ar + 1 + A) - ar - 1;
    int n = 0;
    int LG = log2(A);
    for (int i = 1; i <= N; i ++) {
        int x = lower_bound(ar + 1, ar + 1 + A, a[i]) - ar;
        if (!b[x]) {
            n ++;
            b[x] = 1;
            c[x] ++;
        }
    }
    for (int i = 1; i <= A; i ++) {
        c[i] += c[i - 1];
    }
    for (int i = A; i >= 1; i --) {
        c[i] -= c[i - (i & -i)];
    }
    for (int i = 1; i <= M; i ++) {
        if (qk[i] == 1) {
            int x = lower_bound(ar + 1, ar + 1 + A, qx[i]) - ar;
            if (!b[x]) {
                n ++;
                b[x] = 1;
                for (int j = x; j <= A; j += j & -j) {
                    c[j] ++;
                }
            }
        } else if (qk[i] == 2) {
            int x = lower_bound(ar + 1, ar + 1 + A, qx[i]) - ar;
            if (qx[i] == ar[x] && b[x]) {
                n --;
                b[x] = 0;
                for (int j = x; j <= A; j += j & -j) {
                    c[j] --;
                }
            }
        } else {
            if (n < qx[i]) {
                printf("0\n");
            } else {
                int y = 0, k = qx[i];
                for (int j = LG; j >= 0; j --) {
                    if ((y | 1 << j) <= A && k > c[y | 1 << j]) {
                        k -= c[y | 1 << j];
                        y += 1 << j;
                    }
                }
                printf("%d\n", ar[y + 1]);
            }
        }
    }
    return 0;
}