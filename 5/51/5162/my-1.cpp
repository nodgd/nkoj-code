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

    const int MAX_N = 3000 + 5;
    const int MAX_M = 9000 + 5;
    static int N, M;
    static int ap[MAX_N], al[MAX_N], ar[MAX_N];
    static int av[MAX_M], ai[MAX_N];
    static int f[MAX_M];
    N = read_int();
    for (int i = 1, j = 0; i <= N; i ++) {
        ap[i] = read_int();
        al[i] = read_int();
        ar[i] = read_int();
        av[++ j] = ap[i];
        av[++ j] = ap[i] - al[i];
        av[++ j] = ap[i] + ar[i];
        ai[i] = i;
    }
    sort(av + 1, av + 1 + N * 3);
    M = unique(av + 1, av + 1 + N * 3) - av - 1;
    for (int i = 1; i <= N; i ++) {
        al[i] = lower_bound(av + 1, av + 1 + M, ap[i] - al[i]) - av;
        ar[i] = lower_bound(av + 1, av + 1 + M, ap[i] + ar[i]) - av;
        ap[i] = lower_bound(av + 1, av + 1 + M, ap[i]) - av;
    }
    sort(ai + 1, ai + 1 + N, [&] (int i, int j) {
        return ap[i] < ap[j];
    });
    auto maxeq = [&] (int &x, int y) {
        x = x < y ? y : x;
    };
    
    // printf("av  =");
    // for (int j = 1; j <= M; j ++) {
    //     printf("%d,", av[j]);
    // }
    // printf("\n");

    for (int ii = 1; ii <= N; ii ++) {
        int i = ai[ii];
        for (int j = M; j >= 1; j --) {
            maxeq(f[max(ar[i], j)], f[j] + max(0, av[ar[i]] - max(av[j], av[ap[i]])));
            maxeq(f[max(ap[i], j)], f[j] + max(0, av[ap[i]] - max(av[j], av[al[i]])));
        }
        for (int kk = ii - 1; kk >= 1; kk --) {
            int k = ai[kk];
            if (ar[i] > ap[k] && al[k] < ap[i]) {
                for (int j = M; j >= 1; j --) {
                    maxeq(f[max(ar[k], j)], f[j] + max(0, av[ar[k]] - max(av[j], av[al[i]])));
                }
            }
        }
        // for (int j = M - 1; j >= 1; j --) {
        //     maxeq(f[j], f[j + 1]);
        // }
        // for (int j = br; j >= 1; j --) {
        //     maxeq(f[br], f[j] + min(ar[i], av[br] - av[j]));
        // }
        // for (int j = bp; j >= 1; j --) {
        //     maxeq(f[bp], f[j] + min(al[i], ap[i] - av[j]));
        // }

        for (int j = ar[i]; j >= ap[i]; j --) {
            maxeq(f[j], f[j + 1] - av[j + 1] + av[j]);
        }
        // printf("i=%d,f=", i);
        // for (int j = 1; j <= M; j ++) {
        //     printf("%d,", f[j]);
        // }
        // printf("\n");
    }
    int ans = 0;
    for (int j = 1; j <= M; j ++) {
        maxeq(ans, f[j]);
    }
    printf("%d\n", ans);
    return 0;
}