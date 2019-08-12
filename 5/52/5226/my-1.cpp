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

    int N, M;
    N = read_int();
    M = read_int();
    int s = 0;
    int ans = 0;
    for (int i = 1; i <= N; i ++) {
        int a = read_int();
        if (s + a <= M) {
            s += a;
        } else {
            s = a;
            ans ++;
        }
    }
    ans += s > 0;
    printf("%d\n", ans);
    return 0;
}