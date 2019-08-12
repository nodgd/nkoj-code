#include <cstdio>
#include <algorithm>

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

    const int MAX_N = 100 + 5;
    static int a[MAX_N];
    int M = read_int();
    int N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    sort(a + 1, a + 1 + N);
    if (a[1] != 1) {
        printf("-1\n");
        return 0;
    }
    a[++ N] = M + 1;
    int ms = 1, ans = 1;
    for (int i = 2; i <= N; i ++) {
        if (a[i] > M + 1) {
            a[i] = M + 1;
        }
        if (a[i] > ms + 1) {
            int t = (a[i] - ms - 2) / a[i - 1] + 1; 
            ans += t;
            ms += t * a[i - 1];
        }
        if (ms >= M) {
            break;
        }
    }
    printf("%d\n", ans);
    return 0;
}