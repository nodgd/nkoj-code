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
    int N = 52, M;
    const int MAX_N = 52 + 5;
    const int INF32 = 999999999;
    static int dis[MAX_N];
    static int edge[MAX_N][MAX_N];
    static bool dis_ok[MAX_N];
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            edge[i][j] = INF32;
        }
        edge[i][i] = 0;
        dis[i] = INF32;
    }
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        int x = read_visible_char();
        int y = read_visible_char();
        int z = read_int();
        x = x >= 'a' ? x - 'a' + 1 : x - 'A' + 27;
        y = y >= 'a' ? y - 'a' + 1 : y - 'A' + 27;
        if (edge[x][y] > z) {
            edge[x][y] = z;
            edge[y][x] = z;
        }
    }
    dis[N] = 0;
    for (int i = 1; i <= N; i ++) {
        int k = -1;
        for (int j = 1; j <= N; j ++) {
            if (!dis_ok[j] && (k == -1 || dis[k] > dis[j])) {
                k = j;
            }
        }
        dis_ok[k] = true;
        if (k >= 27 && k != N) {
            printf("%c %d\n", (char)(k - 27 + 'A'), dis[k]);
            break;
        }
        for (int j = 1; j <= N; j ++) {
            if (dis[j] > dis[k] + edge[k][j]) {
                dis[j] = dis[k] + edge[k][j];
            }
        }
    }
    return 0;
}