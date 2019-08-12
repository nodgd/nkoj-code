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

    const int MAX_N = 50 + 5;
    int N, n;
    static long long a[MAX_N], b[MAX_N], c[MAX_N];
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int64();
    }
    sort(a + 1, a + 1 + N);
    for (int i = 1; i <= N; i ++) {
        b[i] = a[i];
    }
    n = 0;
    for (int i = 1, j = 1, k = 1; i < N; i ++) {
        long long x = j <= N && (k > n || b[j] < c[k]) ? b[j ++] : c[k ++];
        long long y = j <= N && (k > n || b[j] < c[k]) ? b[j ++] : c[k ++];
        c[++ n] = x * y + 1;
    }
    long long ans1 = c[N - 1];
    for (int i = 1; i <= N; i ++) {
        b[i] = a[N - i + 1];
    }
    n = 0;
    for (int i = 1, j = 1, k = 1; i < N; i ++) {
        long long x = j <= N && (k > n || b[j] > c[k]) ? b[j ++] : c[k ++];
        long long y = j <= N && (k > n || b[j] > c[k]) ? b[j ++] : c[k ++];
        c[++ n] = x * y + 1;
    }
    long long ans2 = c[N - 1];
    printf("%lld\n", ans1 - ans2);
    return 0;
}