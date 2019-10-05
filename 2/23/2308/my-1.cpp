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

    const int MAX_N = 200 + 5;
    static int N;
    static int tim[MAX_N], edge[MAX_N][MAX_N];
    static int deg[MAX_N], q[MAX_N], q_head, q_tail;
    static int fe[MAX_N], fl[MAX_N];
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        tim[i] = read_int();
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            if (i != j) {
                edge[j][i] = read_int();
                if (edge[j][i]) {
                    deg[i] ++;
                }
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        if (deg[i] == 0) {
            q[++ q_tail] = i;
        }
    }
    while (q_head != q_tail) {
        int u = q[++ q_head];
        for (int v = 1; v <= N; v ++) {
            if (edge[u][v] && -- deg[v] == 0) {
                q[++ q_tail] = v;
            }
        }
    }
    if (q_head < N) {
        printf("-1\n");
        return 0;
    }
    int ans = 0;
    for (int i = 1; i <= N; i ++) {
        int u = q[i];
        for (int v = 1; v <= N; v ++) {
            if (edge[v][u] && fe[u] < fe[v]) {
                fe[u] = fe[v];
            }
        }
        fe[u] += tim[u];
        ans = ans < fe[u] ? fe[u] : ans;
    }
    printf("%d\n", ans);
    for (int i = N; i >= 1; i --) {
        int u = q[i];
        fl[u] = ans;
        for (int v = 1; v <= N; v ++) {
            if (edge[u][v] && fl[u] > fl[v] - tim[v]) {
                fl[u] = fl[v] - tim[v];
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        if (fe[i] == fl[i]) {
            printf("%d ", i);
        }
    }
    printf("\n");
    return 0;
}