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

    const int MAX_N = 100000 + 5;
    const int MAX_M = 200000 + 5;
    static int N, K, E;
    static int ey[MAX_M], ez[MAX_M], enext[MAX_M], elast[MAX_N];
    static int dis[MAX_N], inq[MAX_N], qtim[MAX_N];
    N = read_int();
    K = read_int();
    auto add_edge = [&] (int x, int y, int z) {
        ey[++ E] = y;
        ez[E] = z;
        enext[E] = elast[x];
        elast[x] = E;
    };
    for (int i = 1; i <= K; i ++) {
        int k = read_int();
        int a = read_int();
        int b = read_int();
        if (k == 1) {
            add_edge(a, b, 0);
            add_edge(b, a, 0);
        } else if (k == 2) {
            add_edge(a, b, 1);
        } else if (k == 3) {
            add_edge(b, a, 0);
        } else if (k == 4) {
            add_edge(b, a, 1);
        } else {
            add_edge(a, b, 0);
        }
    }
    queue<int> q;
    for (int i = 1; i <= N; i ++) {
        q.push(i);
        dis[i] = 1;
        inq[i] = 1;
        qtim[i] = 1;
    }
    while (q.size()) {
        int u = q.front();
        fprintf(stderr, "u=%d\n", u);
        q.pop();
        inq[u] = 0;
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (dis[v] < dis[u] + ez[j]) {
                dis[v] = dis[u] + ez[j];
                if (!inq[v]) {
                    if (++ qtim[v] == N) {
                        printf("-1\n");
                        return 0;
                    }
                    inq[v] = 1;
                    q.push(v);
                }
            }
        }
    }
    i64 ans = 0;
    for (int i = 1; i <= N; i ++) {
        ans += dis[i];
    }
    printf("%lld\n", ans);
    return 0;
}