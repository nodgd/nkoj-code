#include <stdio.h>
#include <stdlib.h>

#define MAX_N 200005

int N, a[MAX_N], b[MAX_N], c[MAX_N][3];
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];

void judge_exit(int score) {
    printf("%d\n", score);
    exit(0);
}

int main() {
    FILE *f = fopen("INPUT.TXT", "r");
    fscanf(f, "%d", &N);
    for (int i = 1, j = 1; i < N; i ++) {
        int x, y;
        fscanf(f, "%d%d", &x, &y);
        ey[j] = y;
        enext[j] = elast[x];
        elast[x] = j ++;
        ey[j] = x;
        enext[j] = elast[y];
        elast[y] = j ++;
    }
    fclose(f);
    
    f = fopen("OUTPUT.TXT", "r");
    for (int i = 1; i <= N; i ++) {
        if (fscanf(f, "%d", &a[i]) != 1 || a[i] < 1 || a[i] > N || b[a[i]]) {
            judge_exit(0);
        }
        b[a[i]] = 1;
    }
    fclose(f);

    for (int i = 1, j = 1; i < N; i ++, j += 2) {
        int x = ey[j + 1], y = ey[j];
        c[x][a[y] % 3] ++;
        c[y][a[x] % 3] ++;
    }
    for (int i = 1, j = 1; i < N; i ++, j += 2) {
        int x = ey[j + 1], y = ey[j];
        c[x][a[y] % 3] --;
        c[y][a[x] % 3] --;
        if (c[x][1] && c[y][1] || c[x][2] && c[y][2]) {
            judge_exit(0);
        }
        c[x][a[y] % 3] ++;
        c[y][a[x] % 3] ++;
    }
    judge_exit(1);
    return 0;
}