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

    static const int MAX_N = 300000 + 5;
    static const int MAX_ST = 1 << 20 | 5;
    static int N, M;
    static int bro[MAX_N], son[MAX_N], hei[MAX_N], hson[MAX_N];
    static vector<i64> f[MAX_N];
    struct Segment {
        int l, r, a;
        inline bool operator < (const Segment &b) const {
            return l < b.l || (l == b.l && r > b.r);
        }
    };
    static Segment a[MAX_N];
    N = read_int();
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        a[i].l = read_int();
        a[i].r = read_int();
        a[i].a = read_int();
    }
    sort(a + 1, a + 1 + M);
    stack<int> s;
    for (int i = 1; i <= M; i ++) {
        while (s.size() && a[s.top()].r <= a[i].l) {
            s.pop();
        }
        int fa = s.size() ? s.top() : M + 1;
        bro[i] = son[fa];
        son[fa] = i;
        s.push(i);
    }
    function<void(int)> dfs = [&] (int u) {
        hei[u] = 1;
        for (int v = son[u]; v; v = bro[v]) {
            dfs(v);
            if (hei[u] <= hei[v]) {
                hei[u] = hei[v] + 1;
                hson[u] = v;
            }
        }
    };
    dfs(M + 1);
    function<void(int)> dp = [&] (int u) {
        if (son[u] == 0) {
            f[u].push_back(a[u].a);
            return;
        }
        if (hson[u]) {
            dp(hson[u]);
            f[u].swap(f[hson[u]]);
        }
        for (int v = son[u]; v; v = bro[v]) {
            if (v != hson[u]) {
                dp(v);
                for (int i = 0; i < f[v].size(); i ++) {
                    f[u][i] += f[v][i];
                }
                for (int i = f[v].size(); i < f[u].size(); i ++) {
                    f[u][i] += f[v].back();
                }
                f[v].clear();
            }
        }
        i64 au = a[u].a;
        f[u].push_back(f[u].back() + au);
        for (int i = f[u].size() - 1; i >= 1; i --) {
            f[u][i] = max(f[u][i], f[u][i - 1] + au);
        }
        f[u][0] = max(f[u][0], au);
        // printf("u=%d,f=", u);
        // for (int i = 0; i < f[u].size(); i ++) {
        //     printf("%d,", f[u][i]);
        // }
        // printf("\n");
    };
    dp(M + 1);
    for (int j = 0; j < f[M + 1].size() && j < M; j ++) {
        printf("%lld\n", f[M + 1][j]);
    }
    for (int j = f[M + 1].size(); j < M; j ++) {
        printf("%lld\n", f[M + 1].back());
    }
    return 0;
}