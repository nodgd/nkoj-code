#include <cstdio>
#include <queue>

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
    const int MAX_N = 100 + 5;
    static char a[MAX_N][MAX_N];
    int N = read_int();
    int M = read_int();
    for (int i = 1; i <= N; i ++) {
        read_string(a[i] + 1);
    }
    auto bfs = [&] (int x, int y) {
        queue<pair<int,int>> que;
        que.push(make_pair(x, y));
        a[x][y] = '-';
        while (!que.empty()) {
            x = que.front().first;
            y = que.front().second;
            que.pop();
            for (int dx = -2; dx <= 2; dx ++) {
                for (int dy = -2; dy <= 2; dy ++) {
                    if (x + dx >= 1 && x + dx <= N &&
                        y + dy >= 1 && y + dy <= M &&
                        (dx >= 0 ? dx : -dx) + (dy >= 0 ? dy : -dy) <= 2 &&
                        a[x + dx][y + dy] == '#') {
                        a[x + dx][y + dy] = '-';
                        que.push(make_pair(x + dx, y + dy));
                    }
                }
            }
        }
    };
    int ans = 0;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            if (a[i][j] == '#') {
                ans ++;
                bfs(i, j);
            }
        }
    }
    printf("%d\n", ans);
    return 0;
}