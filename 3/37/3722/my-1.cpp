#include <cstdio>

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

    const int MAX_N = 500000 + 5;
    int N;
    static int b[MAX_N];
    static long long c[MAX_N];
    long long ans = 0;
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        int a = read_int();
        long long t = 0;
        for (int j = a - 1; j >= 1; j -= j & -j) {
            t += b[j];
        }
        ans += t * (t - 1) / 2;
        t = 0;
        for (int j = a - 1; j >= 1; j -= j & -j) {
            t += c[j];
        }
        ans -= t;
        t = 0;
        for (int j = a; j >= 1; j -= j & -j) {
            t += b[j];
        }
        for (int j = a; j <= N; j += j & -j) {
            c[j] += t;
        }
        for (int j = a; j <= N; j += j & -j) {
            b[j] ++;
        }
    }
    printf("%lld\n", ans);
    return 0;
}