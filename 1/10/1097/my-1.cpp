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
    const int INF32 = 999999999;
    static int dis[MAX_N][MAX_N];
    int N = read_int();
    int M = read_int();
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            dis[i][j] = INF32;
        }
        dis[i][i] = 0;
    }
    for (int i = 1; i <= M; i ++) {
        int x = read_int();
        int y = read_int();
        dis[x][y] = 1;
        dis[y][x] = 1;
    }
    for (int k = 1; k <= N; k ++) {
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                if (dis[i][j] > dis[i][k] + dis[k][j]) {
                    dis[i][j] = dis[i][k] + dis[k][j];
                }
            }
        }
    }
    int P = read_int();
    for (int i = 1; i <= P; i ++) {
        int x = read_int();
        int y = read_int();
        int ans = 0;
        for (int j = 1; j <= N; j ++) {
            if (dis[x][y] == dis[x][j] + dis[j][y]) {
                ans ++;
            }
        }
        printf("%d\n", ans);
    }
    return 0;
}