#include <stdio.h>
#include <stdlib.h>

#define MAX_N 100005

int N, i, a[MAX_N], f[MAX_N], g[MAX_N];

int main(int argc, char* argv[]) {
    FILE* fi = fopen(argv[1], "r");
    fscanf(fi, "%d", &N);
    for (i = 1; i <= N; i ++) {
        fscanf(fi, "%d", &a[i]);
    }
    fclose(fi);

    FILE* fa = fopen(argv[3], "r");
    for (i = 1; i < N; i ++) {
        fscanf(fa, "%d", &f[i]);
    }
    fclose(fa);

    FILE* fs = fopen(argv[5], "w");
    FILE* fr = fopen(argv[6], "w");

    FILE* fo = fopen(argv[2], "r");
    if (!fo) {
        fprintf(fs, "0\n");
        fprintf(fr, "找不到输出文件");
        return 0;
    }
    int cnt = 0;
    for (i = 1; i < N; i ++) {
        if (fscanf(fo, "%d", &g[i]) != 1) {
            fprintf(fs, "0\n");
            fprintf(fr, "选手输出过短");
            return 0;
        }
        cnt += f[i] == g[i];
    }
    fclose(fo);

    fprintf(fr, "输出格式正确，共%d个正确答案，正确率%.6lf", cnt, 1.0 * cnt / N);
    int n = N / 100, r;
    for (r = 100; r >= 0; r -= 5) {
        if (cnt >= n * (r < 99 ? r : 99)) {
            fprintf(fs, "%d\n", r / 5);
            break;
        }
    }
    return 0;
}