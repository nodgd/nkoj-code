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
    int N;
    long long M;
    static pair<int, int> a[MAX_N];
    N = read_int();
    M = read_int64();
    for (int i = 1; i <= N; i ++) {
        a[i].first = read_int();
        a[i].second = read_int();
    }
    sort(a + 1, a + 1 + N, [&] (pair<int, int> &x, pair<int, int> &y) {
        int xf = x.first < x.second ? 0 : 1;
        int yf = y.first < y.second ? 0 : 1;
        return xf != yf ? xf < yf : xf ? x.second > y.second : x.first < y.first;
    });
    for (int i = 1; i <= N; i ++) {
        M -= a[i].first;
        if (M <= 0) {
            break;
        }
        M += a[i].second;
    }
    printf(M > 0 ? "TAK\n" : "NIE\n");
    return 0;


    
    return 0;
}

bool cmp(pair<int, int> &x, pair<int, int> &y) {
    return (x.first >= x.second) != (y.first >= y.second) ? (x.first >= x.second) < (y.first >= y.second) : x.first < x.second ? x.first < y.first : x.second > y.second;
}
