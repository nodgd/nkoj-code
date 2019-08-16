#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <ctime>
#include <algorithm>
#include <iostream>
#include <string>
#include <tuple>
#include <vector>
#include <stack>
#include <queue>
#include <set>
#include <map>
#include <functional>

using namespace std;

int main() {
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
    auto read_string = [&] (char* s) {
        char ch = read_char();
        while (!_R_read_eof && ch <= ' ') {
            ch = read_char();
        }
        if (_R_read_eof) {
            return;
        }
        while (ch > ' ') {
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

    const int MAX_N = 300000 + 5;
    const int MAX_E = MAX_N * 2;
    const int INF32 = 999999999;
    int N = read_int();
    int M = read_int();
    static i8 a[MAX_N];
    static int ey[MAX_E], enext[MAX_E], elast[MAX_N];
    int cnt_a = 0;
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        cnt_a += a[i];
    }
    if (cnt_a <= M) {
        printf("0\n");
        return 0;
    }
    for (int i = 1, j = 1; i <= N; i ++) {
        int x = read_int();
        int y = read_int();
        ey[j] = y;
        enext[j] = elast[x];
        elast[x] = j ++;
        ey[j] = x;
        enext[j] = elast[y];
        elast[y] = j ++;
    }
    static int fath[MAX_N], b[MAX_N];
    int bn = 0;
    function<void(int, int)> dfs_init = [&] (int u, int fa) {
        fath[u] = fa;
        for (int j = elast[u]; j; j = enext[j]) {
            if (ey[j] != fa) {
                dfs_init(ey[j], u);
            }
        }
        b[++ bn] = u;
    };
    dfs_init(1, 0);
    for (int i = 2; i <= N; i ++) {
        if (ey[elast[i]] == fath[i]) {
            elast[i] = enext[elast[i]];
        } else {
            for (int j = elast[i]; enext[j]; j = enext[j]) {
                if (ey[enext[j]] == fath[i]) {
                    enext[j] = enext[enext[j]];
                    break;
                }
            }
        }
    }
    auto check = [&] (int T) {
        static int f[MAX_N];
        int cnt = 0;
        for (int i = 1; i <= N; i ++) {
            int u = b[i];
            int minfson = INF32;
            int maxfson = -INF32;
            for (int j = elast[u]; j; j = enext[j]) {
                int v = ey[j];
                int fv = f[v];
                minfson = minfson > fv ? fv : minfson;
                maxfson = maxfson < fv ? fv : maxfson;
            }
            if (minfson == INF32) {
                f[u] = -a[u];
                continue;
            }
            if (maxfson - 1 + minfson < 0) {
                if (minfson == - T) {
                    cnt ++;
                    f[u] = T;
                } else {
                    f[u] = minfson - 1;
                }
            } else {
                f[u] = maxfson - 1;
            }
            if (f[u] == -1 && !a[u]) {
                f[u] = 0;
            } else if (f[u] > N && a[u]) {
                f[u] = -1;
            }
        }
        cnt += f[1] < 0;
        return cnt <= M;
    };
    int l = 1, r = N;
    while (l < r) {
        int mid = l + r >> 1;
        if (check(mid)) {
            r = mid;
        } else {
            l = mid + 1;
        }
    }
    printf("%d\n", l);
    return 0;
}