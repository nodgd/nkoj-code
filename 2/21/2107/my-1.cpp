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

    const int MAX_N = 200000 + 5;
    const int MAX_M = 400000 + 5;
    static int N, M;
    static int ax[MAX_N][2], az[MAX_N][2], af[MAX_N];
    static int qu[MAX_M], qv[MAX_M];
    static int fath[MAX_N], ft[MAX_N];
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        ax[i][0] = read_int();
        ax[i][1] = read_int();
        az[i][0] = M + 1;
        az[i][1] = M + 1;
    }
    for (int i = 1; i <= M; i ++) {
        qu[i] = read_int();
        int h = read_int() - 1;
        qv[i] = ax[qu[i]][h];
        az[qu[i]][h] = i;
    }
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
        ft[i] = M + 1;
    }
    function<int(int)> get_fath = [&] (int i) {
        if (fath[i] != i) {
            int j = get_fath(fath[i]);
            ft[i] = ft[i] > ft[fath[i]] ? ft[fath[i]] : ft[i];
            fath[i] = j;
        }
        return fath[i];
    };
    auto merge = [&] (int i, int j, int t) {
        i = get_fath(i);
        j = get_fath(j);
        if (i < j) {
            fath[j] = i;
            ft[j] = t;
        } else if (i > j) {
            fath[i] = j;
            ft[i] = t;
        }
    };
    for (int i = 1; i <= N; i ++) {
        if (ax[i][0] >= 1 && az[i][0] > M) {
            merge(i, ax[i][0], M + 1);
        }
        if (ax[i][1] >= 1 && az[i][1] > M) {
            merge(i, ax[i][1], M + 1);
        }
    }
    for (int i = M; i >= 1; i --) {
        merge(qu[i], qv[i], i - 1);
    }
    for (int i = 1; i <= N; i ++) {
        int j = get_fath(i);
        if (j != 1) {
            printf("0\n");
        } else if (ft[i] <= M){
            printf("%d\n", ft[i]);
        } else {
            printf("-1\n");
        }
    }
    return 0;
}