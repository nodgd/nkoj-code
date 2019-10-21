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
    const int MAX_LOG = 18;
    static int N, M, B, LOG, last_ans;
    static int f[MAX_N][MAX_LOG][2];
    N = read_int();
    M = read_int();
    B = read_int();
    function<void(int)> get_fath = [&] (int u) {
        if (!f[u][0][0]) {
            return;
        }
        for (int j = 1; ; j ++) {
            if (!f[u][j][0]) {
                int v = f[u][j - 1][0];
                if (!f[v][j - 1][0]) {
                    get_fath(v);
                }
                if (!(f[u][j][0] = f[v][j - 1][0])) {
                    LOG = LOG < j - 1 ? j - 1 : LOG;
                    break;
                }
                f[u][j][1] = max(f[u][j - 1][1], f[v][j - 1][1]);
            }
        }
    };
    for (int i = 1; i <= M; i ++) {
        int op = read_int();
        op = (op + last_ans * B) % 3;
        if (op == 0) {
            int u = read_int();
            int v = read_int();
            u = (u + last_ans * B) % N + 1;
            v = (v + last_ans * B) % N + 1;
            f[u][0][0] = v;
            f[u][0][1] = i;
        } else if (op == 1) {   
            int t = read_int();
            int u = read_int();
            int k = read_int();
            t = (t + last_ans * B) % M;
            u = (u + last_ans * B) % N + 1;
            k = (k + last_ans * B) % N;
            get_fath(u);
            for (int j = LOG; j >= 0; j --) {
                if ((1 << j) <= k) {
                    if (!f[u][j][0] || f[u][j][1] > t) {
                        u = 0;
                        break;
                    }
                    u = f[u][j][0];
                    k -= 1 << j;
                }
            }
            u = k == 0 ? u : 0;
            printf("%d\n", u);
            last_ans = u;
        } else {
            int t = read_int();
            int u = read_int();
            int k = 0;
            t = (t + last_ans * B) % M;
            u = (u + last_ans * B) % N + 1;
            get_fath(u);
            for (int j = LOG; j >= 0; j --) {
                if (f[u][j][0] && f[u][j][1] <= t) {
                    u = f[u][j][0];
                    k += 1 << j;
                }
            }
            printf("%d\n", k);
            last_ans = k;
        }
    }
    return 0;
}