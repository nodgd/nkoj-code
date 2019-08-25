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

    const int MAX_N = 10 + 5;
    int N, ans = 0;
    static pair<int, int> a[MAX_N];
    static int vis[MAX_N];
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i].first = read_int();
        a[i].second = read_int();
    }
    a[0] = make_pair(0, 0);
    auto get_dir = [&] (int j, int k) {
        if (a[k].first > a[j].first && a[k].second == a[j].second) {        //r
            return 0;
        } else if (a[k].second > a[j].second && a[k].first == a[j].first) { //u
            return 1;
        } else if (a[k].first < a[j].first && a[k].second == a[j].second) { //l
            return 2;
        } else if (a[k].second < a[j].second && a[k].first == a[j].first) { //d
            return 3;
        } else {
            return -1;
        }
    };
    function<void(int, int, int)> dfs = [&] (int i, int j, int dir) {
        if (i == N) {
            int d = get_dir(j, 0);
            // if (d != -1 && d != dir) {
            //     for (int k = 1; k <= N; k ++) {
            //         printf("%d%c", vis[k], k < N ? ' ' : '\n');
            //     }
            // }
            ans += d != -1 && d != dir;
            return;
        }
        vis[j] = i;
        for (int k = 1; k <= N; k ++) {
            if (!vis[k]) {
                int d = get_dir(j, k);
                // if (j == 1 && k == 4) {
                //     printf("j = %d, k = %d, d = %d\n", j, k, d);
                // }
                if (d != -1 && d != dir) {
                    dfs(i + 1, k, d);
                }
            }
        }
        vis[j] = 0;
    };
    for (int i = 1; i <= N; i ++) {
        int d = get_dir(0, i);
        if (d != -1) {
            dfs(1, i, d);
        }
    }
    printf("%d\n", ans);
    return 0;
}