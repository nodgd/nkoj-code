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

    typedef pair<int,int> pii;
    const int MAX_N = 1000000 + 5;
    const int P = 1000000007;

    int n;
    static int a[MAX_N];
    static int as[MAX_N];
    int m;
    int len;
    static int f[MAX_N];
    static vector<pair<int,int>> fs[MAX_N];

    n = read_int();
    for (int i = 1; i <= n; i ++) {
        a[i] = read_int();
        as[i] = a[i];
    }
    sort(as + 1, as + 1 + n);
    m = unique(as + 1, as + 1 + n) - as - 1;
    for (int i = 1; i <= n; i ++) {
        a[i] = lower_bound(as + 1, as + 1 + m, a[i]) - as;
    }
    len = 0;
    for (int i = 1; i <= n + 1; i ++) {
        int k = lower_bound(f + 1, f + 1 + len, m + 1 - a[i]) - f;
        f[k] = m + 1 - a[i];
        len = len < k ? k : len;
        int g = k == 1;
        if (k > 1) {
            int p = upper_bound(fs[k - 1].begin(), fs[k - 1].end(), make_pair(a[i], P + 1)) - fs[k - 1].begin();
            g = (fs[k - 1].back().second - (p ? fs[k - 1][p - 1].second : 0) + P) % P;
        }
        if (!fs[k].empty() && fs[k].back().first == a[i]) {
            fs[k].pop_back();
        }
        fs[k].push_back(make_pair(a[i], fs[k].empty() ? g : (g + fs[k].back().second) % P));
    }
    printf("%d %d\n", len - 1, fs[len].back().second);
    return 0;
}
