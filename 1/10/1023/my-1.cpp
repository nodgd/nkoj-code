#include <cstdio>

const int MAX_N = 100 + 5;
const int MAX_M = 100 + 5;

int N, M, T;
char a[MAX_N][MAX_M], tmpA[MAX_N][MAX_M];
int dx[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
int dy[8] = {-1, 0, 1, -1, 1, -1, 0, 1};

int main() {
    scanf("%d%d%d", &M, &N, &T);
    for (int i = 1; i <= N; i ++) {
        scanf("%s", a[i] + 1);
    }
    for (int t = 2; t <= T; t ++) {
        for (int x = 1; x <= N; x ++) {
            for (int y = 1; y <= M; y ++) {
                int cnt = 0;
                for (int k = 0; k < 8; k ++) {
                    int nx = x + dx[k];
                    int ny = y + dy[k];
                    if (nx < 1 || nx > N || ny < 1 || ny > M) {
                        continue;
                    }
                    if (a[nx][ny] == '1') {
                        cnt ++;
                    }
                }
                if (a[x][y] == '0') {
                    if (cnt == 3) {
                        tmpA[x][y] = '1';
                    } else {
                        tmpA[x][y] = '0';
                    }
                } else {
                    if (cnt >= 2 && cnt <= 3) {
                        tmpA[x][y] = '1';
                    } else {
                        tmpA[x][y] = '0';
                    }
                }
            }
        }
        for (int x = 1; x <= N; x ++) {
            for (int y = 1; y <= M; y ++) {
                a[x][y] = tmpA[x][y];
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        printf("%s\n", a[i] + 1);
    }
    return 0;
}