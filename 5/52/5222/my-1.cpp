#include <cstdio>
#include <algorithm>
#include <tuple>

using namespace std;

int main() {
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

    const int MAX_N = 5000 + 5;
    const int MAX_L = 30000 + 5;
    int N, L;
    typedef tuple<int, int, int> t3i;
    static t3i a[MAX_N];
    L = read_int();
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        get<0>(a[i]) = read_int();
        get<1>(a[i]) = read_int();
        get<2>(a[i]) = read_int();
    }
    sort(a + 1, a + 1 + N, [] (t3i &u, t3i &v) {
        return get<1>(u) < get<1>(v);
    });
    static bool b[MAX_L];
    int ans = 0;
    for (int i = 1; i <= N; i ++) {
        int l, r, c;
        tie(l, r, c) = a[i];
        for (int j = l; j <= r; j ++) {
            c -= b[j];
        }
        for (int j = r; j >= l && c > 0; j --) {
            if (!b[j]) {
                b[j] = 1;
                c --;
                ans ++;
            }
        }
    }
    printf("%d\n", ans);
    return 0;
}