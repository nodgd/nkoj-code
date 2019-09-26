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
    const int MAX_M = 400000 + 4;
    static int N, M, P, ans;
    static int ey[MAX_M], enext[MAX_M], elast[MAX_N];
    static int ac[MAX_N], fath[MAX_N];
    static int qc[MAX_N], qans[MAX_N];
    N = read_int();
    M = read_int();
    for (int i = 1, j = 1; i <= M; i ++) {
        int x = read_int() + 1;
        int y = read_int() + 1;
        ey[j] = y;
        enext[j] = elast[x];
        elast[x] = j ++;
        ey[j] = x;
        enext[j] = elast[y];
        elast[y] = j ++;
    }
    P = read_int();
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
        ac[i] = P + 1;
    }
    for (int i = 1; i <= P; i ++) {
        qc[i] = read_int() + 1;
        ac[qc[i]] = i;
    }
    function<int(int)> get_fath = [&] (int i) {
        return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
    };
    auto merge = [&] (int a, int b) {
        a = get_fath(a);
        b = get_fath(b);
        if (a != b) {
            fath[a] = b;
            ans --;
        }
    };
    ans = N - P;
    for (int u = 1; u <= N; u ++) {
        if (ac[u] > P) {
            for (int j = elast[u]; j; j = enext[j]) {
                int v = ey[j];
                if (ac[v] > P) {
                    merge(u, v);
                }
            }
        }
    }
    qans[P] = ans;
    for (int i = P; i >= 1; i --) {
        int u = qc[i];
        ans ++;
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (ac[v] >= i) {
                merge(u, v);
            }
        }
        qans[i - 1] = ans;
    }
    for (int i = 0; i <= P; i ++) {
        printf("%d\n", qans[i]);
    }
    return 0;
}