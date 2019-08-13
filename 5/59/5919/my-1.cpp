#include <cstdio>
#include <cstring>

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

    const int MAX_N = 100000 + 5;
    char a[MAX_N], b[MAX_N];
    int N, n;
    read_string(a);
    N = strlen(a);
    n = 0;
    for (int i = 0; i < N; i ++) {
        if (n > 0 && a[i] != b[n - 1]) {
            n --;
        } else {
            b[n ++] = a[i];
        }
    }
    printf("%d\n", N - n);
    return 0;
}