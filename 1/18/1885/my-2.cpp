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
    static int N, LOG, h[MAX_N];
    static int goa[MAX_N], gob[MAX_N];
    static int go[MAX_N][MAX_LOG];
    static int dis[MAX_N][MAX_LOG][2];
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        h[i] = read_int();
    }
    set<pair<long long, int>> s;
    s.insert(make_pair(-10000000000ll, 0));
    s.insert(make_pair(-100000000000ll, 0));
    s.insert(make_pair(10000000000ll, 0));
    s.insert(make_pair(100000000000ll, 0));
    for (int i = N; i >= 1; i --) {
        auto l2 = s.insert(make_pair(h[i], i)).first;
        auto r2 = l2 --;
        auto l1 = l2 --;
        auto r1 = (++ r2) ++;
        if (h[i] - l1->first <= r1->first - h[i]) {
            gob[i] = l1->second;
            if (h[i] - l2->first <= r1->first - h[i]) {
                goa[i] = l2->second;
            } else {
                goa[i] = r1->second;
            }
        } else {
            gob[i] = r1->second;
            if (h[i] - l1->first <= r2->first - h[i]) {
                goa[i] = l1->second;
            } else {
                goa[i] = r2->second;
            }
        }
    }
    for (int i = N; i >= 1; i --) {
        int i1 = goa[i];
        int i2 = gob[i1];
        go[i][0] = i2;
        dis[i][0][0] = !i1 ? 0 : abs(h[i1] - h[i]);
        dis[i][0][1] = !i2 ? 0 : abs(h[i2] - h[i1]);
        for (int j = 1; ; j ++) {
            int k = go[i][j - 1];
            go[i][j] = go[k][j - 1];
            dis[i][j][0] = dis[i][j - 1][0] + dis[k][j - 1][0];
            dis[i][j][1] = dis[i][j - 1][1] + dis[k][j - 1][1];
            if (!go[i][j]) {
                LOG = LOG < j - 1 ? j - 1 : LOG;
                break;
            }
        }
    }
    function<void(int,int,int&,int&)> gogogo = [&] (int i, int x, int &xa, int &xb) {
        xa = 0;
        xb = 0;
        for (int j = LOG; j >= 0; j --) {
            if (go[i][j] && x >= dis[i][j][0] + dis[i][j][1]) {
                x -= dis[i][j][0] + dis[i][j][1];
                xa += dis[i][j][0];
                xb += dis[i][j][1];
                i = go[i][j];
            }
        }
        if (goa[i] && x >= abs(h[i] - h[goa[i]])) {
            xa += abs(h[i] - h[goa[i]]);
        }
    };
    [&] () {
        int X0 = read_int();
        int ans_a = 0, ans_b = 1, ans_i = 0;
        for (int i = 1; i <= N; i ++) {
            int xa, xb;
            gogogo(i, X0, xa, xb);
            long long tmp = 1ll * ans_a * xb - 1ll * xa * ans_b;
            if (!ans_i || !ans_b && (xb || h[ans_i] < h[i]) || xb && (tmp > 0 || tmp == 0 && h[ans_i] < h[i])) {
                ans_a = xa;
                ans_b = xb;
                ans_i = i;
            }
        }
        printf("%d\n", ans_i);
    } ();
    [&] () {
        int M = read_int();
        for (int i = 1; i <= M; i ++) {
            int s = read_int();
            int x = read_int();
            int xa, xb;
            gogogo(s, x, xa, xb);
            printf("%d %d\n", xa, xb);
        }
    } ();
    return 0;
}