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

    const int MAX_N = 100000 + 5;
    int N, P, Q;
    static int a[MAX_N], b[MAX_N], c[MAX_N];
    static long long d[MAX_N];
    N = read_int();
    P = read_int();
    Q = read_int();
    long long l = 0, r = 0;
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        b[i] = read_int();
        c[i] = read_int();
        d[i] = 1ll * ((a[i] - 1) / c[i] + 1) * b[i];
        r = r < d[i] ? d[i] : r;
    }
    auto check = [&] (long long x) {
        static int e[MAX_N];
        int n = 0;
        for (int i = 1; i <= N; i ++) {
            if (d[i] >= x) {
                long long t = a[i] - x / b[i] * c[i];
                if (t >= 0) {
                    e[++ n] = t;
                }
            }
        }
        if (n <= P) {
            return true;
        }
        nth_element(e + 1, e + n - P, e + 1 + n);
        int q = Q;
        for (int i = 1; i <= n - P && q >= 0; i ++) {
            q -= e[i];
        }
        return q >= 0;
    };
    while (l < r) {
        long long mid = l + r >> 1;
        if (check(mid)) {
            r = mid;
        } else {
            l = mid + 1;
        }
    }
    printf("%lld\n", l);
    return 0;
}