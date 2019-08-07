#include <cstdio>

using namespace std;

const int MAX_N = 9 + 5;

int N;
char op[MAX_N];

void dfs_check() {
    int res = 0;
    int tmp = 0;
    char tmp_op = '+';
    for (int i = 1; i <= N; i ++) {
        tmp = tmp * 10 + i;
        if (op[i] != ' ') {
            if (tmp_op == '+') {
                res += tmp;
            } else {
                res -= tmp;
            }
            tmp_op = op[i];
            tmp = 0;
        }
    }
    if (tmp_op == '+') {
        res += tmp;
    } else {
        res -= tmp;
    }
    if (res == 0) {
        for (int i = 1; i <= N; i ++) {
            printf("%d%c", i, i < N ? op[i] : '\n');
        }
    }
}

void dfs(int i) {
    if (i == N) {
        dfs_check();
        return;
    }
    op[i] = ' ';
    dfs(i + 1);
    op[i] = '+';
    dfs(i + 1);
    op[i] = '-';
    dfs(i + 1);
}

int main() {
    scanf("%d", &N);
    dfs(1);
    return 0;
}