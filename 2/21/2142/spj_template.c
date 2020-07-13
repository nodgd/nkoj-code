//int ans = -1;

#include <stdio.h>
#include <stdlib.h>

int N, M;
int ex[500], ey[500];
int S;

void judge_exit(int score) {
    printf("%d\n", score);
    exit(0);
}

int main() {
    FILE* fi = fopen("INPUT.TXT", "r");
    FILE* fo = fopen("OUTPUT.TXT", "r");
    fscanf(fi, "%d %d", &N, &M);
    {
        int x = 0;
        for (int i = 1; i <= N >> 1; i ++) {
            if (fscanf(fo, "%d", &x) != 1 || x < 1 || x > N || (S >> x & 1)) {
                judge_exit(0);
            }
            S |= 1 << x;
        }
        if (fscanf(fo, "%d", &x) == 1) {
            judge_exit(0);
        }
    }
    int cnt = 0;
    for (int i = 1; i <= M; i ++) {
        int x, y;
        fscanf(fi, "%d%d", &x, &y);
        if ((S >> x & 1) ^ (S >> y & 1)) {
            cnt ++;
        }
    }
    if (cnt != ans) {
        judge_exit(0);
    }
    judge_exit(1);
    return 0;
}