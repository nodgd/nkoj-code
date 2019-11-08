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

    const int MAX_N = 200000 + 5;
    const int P[2] = {1000000007, 1000000009};
    const int B = 100000007;
    static int N, a[MAX_N];
    static int hl[MAX_N][2], hr[MAX_N][2];
    static int ans_n;
    static vector<int> ans_k;
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    for (int i = N; i >= 1; i --) {
        hr[i][0] = (1ll * hr[i + 1][0] * B + a[i]) % P[0];
        hr[i][1] = (1ll * hr[i + 1][1] * B + a[i]) % P[1];
    }
    for (int i = 1; i <= N; i ++) {
        hl[i][0] = (1ll * hl[i - 1][0] * B + a[i]) % P[0];
        hl[i][1] = (1ll * hl[i - 1][1] * B + a[i]) % P[1];
    }
    int b[2] = {1, 1};
    for (int k = 1; k <= N; k ++) {
        set<pair<int, int>> s;
        b[0] = 1ll * b[0] * B % P[0];
        b[1] = 1ll * b[1] * B % P[1];
        for (int i = 1; i + k - 1 <= N; i += k) {
            int t0 = (hr[i][0] - 1ll * hr[i + k][0] * b[0]) % P[0];
            t0 += t0 < 0 ? P[0] : 0;
            int t1 = (hr[i][1] - 1ll * hr[i + k][1] * b[1]) % P[1];
            t1 += t1 < 0 ? P[1] : 0;
            if (s.count(make_pair(t0, t1))) {
                continue;
            }
            int t2 = (hl[i + k - 1][0] - 1ll * hl[i - 1][0] * b[0]) % P[0];
            t2 += t2 < 0 ? P[0] : 0;
            int t3 = (hl[i + k - 1][1] - 1ll * hl[i - 1][1] * b[1]) % P[1];
            t3 += t3 < 0 ? P[1] : 0;
            if (s.count(make_pair(t2, t3))) {
                continue;
            }
            s.insert(make_pair(t2, t3));
        }
        if (ans_n < s.size()) {
            ans_n = s.size();
            ans_k.clear();
        }
        if (ans_n == s.size()){
            ans_k.push_back(k);
        }
        s.clear();
    }
    printf("%d %d\n", ans_n, ans_k.size());
    for (int i = 0; i < ans_k.size(); i ++) {
        printf("%d%c", ans_k[i], i + 1 < ans_k.size() ? ' ' : '\n');
    }
    return 0;
}