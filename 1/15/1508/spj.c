#include <stdio.h>
#include <stdlib.h>

#define MAX_N 105

int N, a[MAX_N], b[MAX_N], c[MAX_N];
int fb[MAX_N], fc[MAX_N];

void judge_exit(int score) {
    printf("%d\n", score);
    exit(0);
}

int main() {
    FILE* fi = fopen("datax.in", "r");
    fscanf(fi, "%d", &N);
    for (int i = 1; i <= N; i ++) {
        fscanf(fi, "%d", &a[i]);
    }
    for (int i = 1; i <= N; i ++) {
        fscanf(fi, "%d", &b[i]);
    }
    for (int i = 1; i <= N; i ++) {
        fscanf(fi, "%d", &c[i]);
    }
    fclose(fi);

    FILE* fo = fopen("my-1.out", "r");
    for (int i = 1; i <= N; i ++) {
        int j = 0, k = 0;
        if (fscanf(fo, "%d%d", &j, &k) != 2 || 
            j < 1 || j > N || k < 1 || k > N || 
            fb[j] || fc[k] || 
            b[j] + b[j] != a[i] + c[k]) {
            judge_exit(0);
        }
        fb[j] = i;
        fc[k] = i;
    }
    fclose(fo)
    judge_exit(1);
    return 0;
}