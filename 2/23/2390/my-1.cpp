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

    const int MAX_N = 200000 + 5;
    int N;
    static int a[MAX_N];
    static int left_small[MAX_N];
    static pair<int, int> b[MAX_N];
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        b[i].first = a[i];
        b[i].second = i;
    }
    function<void(int, int)> merge_sort = [&] (int l, int r) {
        int mid = l + r >> 1;
        if (l < mid) {
            merge_sort(l, mid);
        }
        if (mid + 1 < r) {
            merge_sort(mid + 1, r);
        }
        static pair<int, int> bb[MAX_N];
        for (int i = l, j = mid + 1, k = l; i <= mid || j <= r; ) {
            if (i <= mid && (j > r || b[i] <= b[j])) {
                bb[k ++] = b[i ++];
            } else {
                left_small[b[j].second] += i - l;
                bb[k ++] = b[j ++];
            }
        }
        for (int i = l; i <= r; i ++) {
            b[i] = bb[i];
        }
    };
    merge_sort(1, N);
    i64 ans1 = 0, ans2 = 0;
    for (int i = 2; i <= N - 1; i ++) {
        int right_small = a[i] - 1 - left_small[i];
        int left_big = i - 1 - left_small[i];
        int right_big = N - i - right_small;
        // printf("%d %d %d %d\n", left_small[i], left_big, right_small, right_big);
        ans1 += 1ll * left_big * right_big;
        ans2 += 1ll * left_small[i] * right_small;
    }
    printf("%lld %lld\n", ans1, ans2);
    return 0;
}