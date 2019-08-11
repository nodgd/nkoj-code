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
    int N, M;
    const int MAX_N = 1000 + 5;
    static int like[MAX_N][MAX_N];
    //scanf("%d%d", &N, &M);
    N = read_int();
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        for (int j = 1; j <= N; j ++) {
            //scanf("%d", &like[i][j]);
            like[i][j] = read_int();
        }
    }
    static bool dead[MAX_N];
    static int prefer[MAX_N];
    static int ticket[MAX_N];
    for (int i = 1; i <= M; i ++) {
        prefer[i] = 1;
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            ticket[j] = 0;
        }
        for (int j = 1; j <= M; j ++) {
            for (; dead[like[j][prefer[j]]]; prefer[j] ++);
            ticket[like[j][prefer[j]]] ++;
        }
        int kill = -1;
        for (int j = 1; j <= N; j ++) {
            if (!dead[j] && (kill == -1 || ticket[kill] >= ticket[j])) {
                kill = j;
            }
        }
        dead[kill] = true;
        printf("%d\n", kill);
    }
    return 0;
}
