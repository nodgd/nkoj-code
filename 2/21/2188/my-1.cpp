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
    const int MAX_LOG = 18;
    typedef pair<int, int> pii;
    static int N, M, LOG;
    static pii a[MAX_N];
    static int ne[MAX_N][MAX_LOG];
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i].first = read_int();
        a[i].second = read_int();
    }
    sort(a + 1, a + 1 + N);
    int n = 0;
    for (int i = 1; i <= N; i ++) {
        while (n > 0 && a[n].second >= a[i].second) {
            n --;
        }
        if (n == 0 || a[n].first < a[i].first) {
            a[++ n] = a[i];
        }
    }
    N = n;
    for (int i = N; i >= 1; i --) {
        int next = lower_bound(a + 1, a + 1 + N, make_pair(a[i].second, 0)) - a;
        ne[i][0] = next <= N ? next : 0;
        for (int j = 1; ; j ++) {
            ne[i][j] = ne[ne[i][j - 1]][j - 1];
            if (!ne[i][j]) {
                LOG = LOG < j - 1 ? j - 1 : LOG;
                break;
            }
        }
    }
    auto query = [&] (int l, int r) {
        int i = lower_bound(a + 1, a + 1 + N, make_pair(l, 0)) - a;
        if (i > N || a[i].second > r) {
            return 0;
        }
        int res = 1;
        for (int j = LOG; j >= 0; j --) {
            int ii = ne[i][j];
            if (ii && a[ii].second <= r) {
                res += 1 << j;
                i = ii;
            }
        }
        return res;
    };
    for (int i = 1; i <= M; i ++) {
        int l = read_int();
        int r = read_int();
        int res = query(l, r);
        printf("%d\n", res);
    }
    return 0;
}