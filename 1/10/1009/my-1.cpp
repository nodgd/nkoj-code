#include <cstdio>

const int MAX_R = 200 + 5;
const int MAX_C = 200 + 5;

int R, C;
int h[MAX_R][MAX_C];
int f[MAX_R][MAX_C];

bool isOutside(int x, int y) {
    return x < 1 || x > R || y < 1 || y > C;
}

void findPath(int x, int y) {
    static int dx[4] = {-1, 1, 0, 0};
    static int dy[4] = {0, 0, -1, 1};
    if (f[x][y] != 0) {
        return;
    }
    int result = 1;
    for (int k = 0; k < 4; k ++) {
        int nx = x + dx[k];
        int ny = y + dy[k];
        if (isOutside(nx, ny)) {
            continue;
        }
        if (h[x][y] > h[nx][ny]) {
            findPath(nx, ny);
            int tmp = f[nx][ny] + 1;
            if (result < tmp) {
                result = tmp;
            }
        }
    }
    f[x][y] = result;
}

int main() {
    scanf("%d%d", &R, &C);
    for (int i = 1; i <= R; i ++) {
        for (int j = 1; j <= C; j ++) {
            scanf("%d", &h[i][j]);
        }
    }
    for (int i = 1; i <= R; i ++) {
        for (int j = 1; j <= C; j ++) {
            findPath(i, j);
        }
    }
    int ans = 0;
    for (int i = 1; i <= R; i ++) {
        for (int j = 1; j <= C; j ++) {
            if (ans < f[i][j]) {
                ans = f[i][j];
            }
        }
    }
    printf("%d\n", ans);
    return 0;
}