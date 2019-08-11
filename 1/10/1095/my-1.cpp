#include <cstdio>

using namespace std;

int main() {
    static char read_buf[1 << 20];
    char* read_ptr = read_buf;
    char* read_end = read_buf;
    auto read_char = [&] () {
        if (read_ptr == read_end) {
            read_end = read_buf + fread(read_buf, 1, 1 << 20, stdin);
            read_ptr = read_buf;
        }
        return *read_ptr ++;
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
    const int MAX_N = 1000000 + 5;
    const int MAX_M = 2000 + 5;
    int N, M, color = 0, ans = 999999999;
    static int a[MAX_N];
    static int cnt[MAX_M];
    N = read_int();
    M = read_int();
    for (int i = 1, j = 1; i <= N; i ++) {
        a[i] = read_int();
        color += cnt[a[i]] ++ == 0;
        for (; j <= i && cnt[a[j]] > 1; j ++) {
            cnt[a[j]] --;
        }
        ans = color == M && ans > i - j + 1 ? i - j + 1 : ans;
    }
    printf("%d\n", ans);
    return 0;
}