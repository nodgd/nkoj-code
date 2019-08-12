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
    int N, M;
    pair<int, int> a[MAX_N];
    N = read_int();
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        a[i].first = read_int();
        a[i].second = read_int();
    }
    sort(a + 1, a + 1 + M);
    int r1 = 0, r2 = 0, ans = 0;
    for (int i = 1; i <= M; i ++) {
        if (a[i].first > r2 + 1) {
            ans = -1;
            break;
        } else if (a[i].first > r1 + 1) {
            r1 = r2;
            ans ++;
            if (r1 >= N) {
                break;
            }
        }
        r2 = r2 < a[i].second ? a[i].second : r2;
    }
    if (r2 < N) {
        ans = -1;
    } else if (r1 < N) {
        ans ++;
    }
    printf("%d\n", ans);
    return 0;
}