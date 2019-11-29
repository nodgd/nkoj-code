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

    const int MAX_N = 2000 + 5;
    static int N, M, Amax, Amin;
    static int a[MAX_N][MAX_N];
    static int al[MAX_N], ar[MAX_N];
    N = read_int();
    M = read_int();
    Amax = 0;
    Amin = 1999999999;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            int x = read_int();
            Amax = Amax < x ? x : Amax;
            Amin = Amin > x ? x : Amin;
            a[i][j] = x;
        }
    }
    // printf("Amax=%d,Amin=%d\n", Amax, Amin);
    auto solve = [&] () {
        // for (int i = 1; i <= N; i ++) {
        //     for (int j = 1; j <= M; j ++) {
        //         printf("%d%c", a[i][j], j < M ? ' ' : '\n');
        //     }
        // }
        int D = 0;
        for (int i = 1; i <= N; i ++) {
            al[i] = 1;
            ar[i] = M;
        }
        ar[0] = 0;
        al[N + 1] = M + 1;
        int R = 0;
        while (true) {
            bool ok = true;
            int d = 1999999999;
            for (int i = 1; i <= N; i ++) {
                int j = ar[i];
                while (j > ar[i - 1] && a[i][j] <= Amin + D) {
                    j --;
                }
                if (j > ar[i - 1]) {
                    d = min(d, a[i][j] - Amin - D);
                }
                ar[i] = j;
            }
            for (int i = N; i >= 1; i --) {
                int j = al[i];
                while (j < al[i + 1] && a[i][j] >= Amax - D) {
                    j ++;
                }
                if (j < al[i + 1]) {
                    d = min(d, Amax - D - a[i][j]);
                }
                al[i] = j;
                ok = ok && al[i] > ar[i];
            }
            // printf("D=%d,d=%d\n", D, d);
            // printf("al=");
            // for (int i = 1; i <= N; i ++) {
            //     printf("%d,", al[i]);
            // }
            // printf("\n");
            // printf("ar=");
            // for (int i = 1; i <= N; i ++) {
            //     printf("%d,", ar[i]);
            // }
            // printf("\n");
            R ++;
            if (ok) {
                // printf("result=%d, R=%d\n", D, R);
                return D;
            }
            D += d;
        }
    };
    // printf("solve1\n");
    int D = solve();
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            a[i][j] = Amax + Amin - a[i][j];
        }
    }
    // printf("solve2\n");
    D = min(D, solve());
    for (int i = 1, j = N; i < j; i ++, j --) {
        for (int k = 1; k <= M; k ++) {
            swap(a[i][k], a[j][k]);
        }
    }
    // printf("solve3\n");
    D = min(D, solve());
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            a[i][j] = Amax + Amin - a[i][j];
        }
    }
    // printf("solve4\n");
    D = min(D, solve());
    printf("%d\n", D);
    return 0;
}