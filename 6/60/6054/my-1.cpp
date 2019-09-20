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
    const int MAX_SEG = 262144 + 5;
    const int MAX_C = 20;
    const short P = 10007;
    static int N, M;
    static short A[MAX_N], B[MAX_N];
    static short C, b[MAX_SEG], an[MAX_SEG];
    static short a[MAX_SEG][MAX_C];
    N = read_int();
    C = read_int();
    for (int i = 1; i <= N; i ++) {
        A[i] = read_int() % P;
    }
    for (int i = 1; i <= N; i ++) {
        B[i] = read_int() % P;
    }
    auto segment_pushup = [&] (int i, int l, int r) {
        b[i] = (int)b[i << 1] * b[i << 1 | 1] % P;
        auto ai = a[i];
        auto al = a[i << 1];
        auto ar = a[i << 1 | 1];
        int n = an[i];
        for (int j = 0; j <= n; j ++) {
            int t = 0;
            for (int k = 0; k <= j; k ++) {
                t += (int)al[k] * ar[j - k];
            }
            ai[j] = t % P;
        }
    };
    function<void(int, int, int)> segment_build = [&] (int i, int l, int r) {
        if (l == r) {
            a[i][1] = A[l];
            a[i][0] = B[l];
            b[i] = a[i][1] + a[i][0];
            b[i] -= b[i] >= P ? P : 0;
            an[i] = 1;
        } else {
            int mid = l + r >> 1;
            segment_build(i << 1, l, mid);
            segment_build(i << 1 | 1, mid + 1, r);
            an[i] = an[i << 1] + an[i << 1 | 1];
            an[i] = an[i] >= C ? C - 1 : an[i];
            segment_pushup(i, l, r);
        }
    };
    segment_build(1, 1, N);
    function<void(int, int, int, int)> segment_modify = [&] (int i, int l, int r, int pos) {
        if (l == r) {
            a[i][1] = read_int() % P;
            a[i][0] = read_int() % P;
            b[i] = a[i][0] + a[i][1];
            b[i] -= b[i] >= P ? P : 0;
        } else {
            int mid = l + r >> 1;
            if (pos <= mid) {
                segment_modify(i << 1, l, mid, pos);
            } else {
                segment_modify(i << 1 | 1, mid + 1, r, pos);
            }
            segment_pushup(i, l, r);
        }
    };
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        int pos = read_int();
        segment_modify(1, 1, N, pos);
        int ans = b[1];
        for (int j = 0; j < C; j ++) {
            ans = ans + P - a[1][j];
        }
        printf("%d\n", ans % P);
    }
    return 0;
}