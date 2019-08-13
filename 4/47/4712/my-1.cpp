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

    static char read_buf[1 << 20];
    char* read_ptr = read_buf;
    char* read_end = read_buf;
    auto read_char = [&] () {
        while (read_ptr == read_end) {
            read_end = read_buf + fread(read_buf, 1, 1 << 20, stdin);
            read_ptr = read_buf;
        }
        return *read_ptr ++;
    };
    auto read_visible_char = [&] () {
        char ch = read_char();
        while (ch <= ' ') {
            ch = read_char();
        }
        return ch;
    };
    auto read_string = [&] (char* s) {
        char ch = read_char();
        while (ch <= ' ') {
            ch = read_char();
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
        while (ch != '-' && (ch < '0' || ch > '9')) {
            ch = read_char();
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
        while (ch != '-' && (ch < '0' || ch > '9')) {
            ch = read_char();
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

    const int MAX_L = 30000 + 5;
    int N, D, L = 0;
    static int a[MAX_L], sa[MAX_L];
    N = read_int();
    D = read_int();
    for (int i = 1; i <= N; i ++) {
        int x = read_int();
        L = L < x ? x : L;
        a[x] ++;
    }
    for (int i = L; i >= 0; i --) {
        sa[i] = sa[i + 1] + a[i];
    }
    map<pair<int, int>, int> f;
    int ans = 0;
    function<int(int, int, int)> dfs = [&] (int i, int v, int c) {
        if (i > L) {
            ans = ans < c ? c : ans;
            return 0;
        } else if (c + sa[i] <= ans) {
            return 0;
        } else if (f.find(make_pair(i, v)) != f.end()) {
            return f[make_pair(i, v)];
        }
        int fiv = 0;
        for (int vv = max(1, v - 1); vv <= v + 1; vv ++) {
            int t = dfs(i + vv, vv, c + a[i]);
            fiv = fiv < t ? t : fiv;
        }
        f[make_pair(i, v)] = fiv += a[i];
        return fiv;
    };
    printf("%d\n", dfs(D, D, 0));
    return 0;
}