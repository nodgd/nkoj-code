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
    
    const int MAX_L = 1000000 + 5;
    int N, L;
    static int ma[MAX_L];
    N = read_int();
    L = 0;
    for (int i = 1; i <= N; i ++) {
        int a = read_int() + 1;
        int b = read_int() + 1;
        ma[b] = ma[b] < a ? a : ma[b];
        L = L < b ? b : L;
    }
    int r = -1, ans = 0;
    for (int b = 0; b <= L; b ++) {
        if (ma[b] && r <= ma[b]) {
            r = b;
            ans ++;
        }
    }
    printf("%d\n", ans);
    return 0;
}