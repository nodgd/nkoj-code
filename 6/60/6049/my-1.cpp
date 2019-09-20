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

    const int MAX_N = 400000 + 5;
    const int MAX_M = 400000 + 5;
    int N, Q, A;
    static int a[MAX_N], anext[MAX_N], alast[MAX_N], afar[MAX_N];
    static int ql[MAX_N], qr[MAX_N], qnext[MAX_N], qlast[MAX_N];
    static int b[MAX_N], c[MAX_N], qans[MAX_N];
    N = read_int();
    A = 0;
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        A = A < a[i] ? a[i] : A;
    }
    for (int i = 1; i <= A; i ++) {
        alast[i] = N + 1;
    }
    for (int i = N; i >= 1; i --) {
        anext[i] = alast[a[i]];
        alast[a[i]] = i;
    }
    for (int i = N; i >= 1; i --) {
        int an = anext[i];
        if (an > N) {
            afar[i] = N + 1;
        } else {
            int ann = anext[an];
            if (ann > N || ann != 2 * an - i) {
                afar[i] = ann;
            } else {
                afar[i] = afar[an];
            }
        }
    }
    // for (int i = 1; i <= N; i ++) {
    //     printf("i, a[i], anext[i], afar[i] = %d, %d, %d, %d\n", i, a[i], anext[i], afar[i]);
    // }
    Q = read_int();
    for (int i = 1; i <= Q; i ++) {
        ql[i] = read_int();
        qr[i] = read_int();
        qnext[i] = qlast[ql[i]];
        qlast[ql[i]] = i;
    }
    for (int i = 1; i <= A; i ++) {
        int k = alast[i];
        if (k <= N) {
            for (int j = k; j <= N; j += j & -j) {
                b[j] ++;
            }
        }
        if (k <= N) {
            for (int j = k; j <= N; j += j & -j) {
                c[j] ++;
            }
        }
        if (afar[k] <= N) {
            for (int j = afar[k]; j <= N; j += j & -j) {
                c[j] --;
            }
        }
    }
    for (int l = 1; l <= N; l ++) {
        for (int qj = qlast[l]; qj; qj = qnext[qj]) {
            int r = qr[qj];
            int sb = 0, sc = 0;
            for (int j = r; j >= 1; j -= j & -j) {
                sb += b[j];
            }
            for (int j = r; j >= 1; j -= j & -j) {
                sc += c[j];
            }
            qans[qj] = sb + !sc;
            // printf("qj, ql, qr, sc, sb, qans = %d, %d, %d, %d, %d, %d\n", qj, l, r, sc, sb, qans[qj]);
        }
        int an = anext[l];
        if (l <= N) {
            for (int j = l; j <= N; j += j & -j) {
                b[j] --;
            }
        }
        if (an <= N) {
            for (int j = an; j <= N; j += j & -j) {
                b[j] ++;
            }
        }
        if (l <= N) {
            for (int j = l; j <= N; j += j & -j) {
                c[j] --;
            }
        }
        if (an <= N) {
            for (int j = an; j <= N; j += j & -j) {
                c[j] ++;
            }
        }
        if (afar[l] <= N && afar[l] != afar[an]) {
            for (int j = afar[l]; j <= N; j += j & -j) {
                c[j] ++;
            }
            if (afar[an] <= N) {
                for (int j = afar[an]; j <= N; j += j & -j) {
                    c[j] --;
                }
            }
        }
    }
    for (int i = 1; i <= Q; i ++) {
        printf("%d\n", qans[i]);
    }
    return 0;
}