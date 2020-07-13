int ans = -1;

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int N, M, K;
char mp[505][505];

void judge_exit(int score) {
    printf("%d\n", score);
    exit(0);
}

int main() {
    FILE *fi = fopen("INPUT.TXT", "r");
    fscanf(fi, "%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        fscanf(fi, "%s", mp[i] + 1);
    }
    fclose(fi);

    FILE *fo = fopen("OUTPUT.TXT", "r");
    if (fscanf(fo, "%d", &K) != 1 || K != ans) {
        judge_exit(0);
    }
    for (int k = 1; k <= K; k ++) {
        int x = -1, y = -1;
        char op[20];
        if (fscanf(fo, "%d%d%s", &x, &y, op) != 3 ||
            x < 1 || x > N || y < 0 || y > M ||
            mp[x][y] != '1') {
            judge_exit(0);
        }
        if (strcmp(op, "DESNO") == 0 && y < M && mp[x][y + 1] != '1') {
            for (int yy = y + 1; yy <= M && mp[x][yy] != '1'; yy ++) {
                mp[x][yy] = '2';
            }
        } else if (strcmp(op, "DOLJE") == 0 && x < N && mp[x + 1][y] != '1') {
            for (int xx = x + 1; xx <= N && mp[xx][y] != '1'; xx ++) {
                mp[xx][y] = '2';
            }
        } else {
            judge_exit(0);
        }
    }
    char buf[20];
    if (fscanf(fo, "%s", buf) == 1) {
        judge_exit(0);
    }
    for (int x = 1; x <= N; x ++) {
        for (int y = 1; y <= M; y ++) {
            if (mp[x][y] == '0') {
                judge_exit(0);
            }
        }
    }
    judge_exit(1);
    return 0;
}