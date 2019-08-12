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

    const int MAX_N = 30 + 5;
    int N;
    static int a[MAX_N];
    static int op[MAX_N * 2];
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    auto reverse = [&] (int n) {
        for (int i = 1, j = n; i < j; i ++, j --) {
            swap(a[i], a[j]);
        }
    };
    int ans = 0;
    for (int i = N; i >= 1; i --) {
        int k = i;
        for (int j = i - 1; j >= 1; j --) {
            if (a[j] > a[k]) {
                k = j;
            }
        }
        if (k != i) {
            if (k != 1) {
                op[++ ans] = N - k + 1;
                reverse(k);
            }
            op[++ ans] = N - i + 1;
            reverse(i);
        }
    }
    printf("%d\n", ans);
    for (int i = 1; i <= ans; i ++) {
        printf("%d%c", op[i], i < ans ? ' ' : '\n');
    }
    return 0;
}