#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_N 1005
#define MAX_M 100005

int A, B, M, D;
int ea[MAX_M], eb[MAX_M];
int da[MAX_N], db[MAX_N];
char ca[MAX_N][MAX_N], cb[MAX_N][MAX_N];
int K;

FILE *fs, *fr;
int full_score;

void judge_exit(int score, const char* msg) {
    fprintf(fs, "%d\n", score);
    fprintf(fr, "%s\n", msg);
    exit(0);
}

int main(int argc, char* argv[]) {
    FILE *fi = fopen(argv[1], "r");
    fscanf(fi, "%d%d%d", &A, &B, &M);
    for (int i = 1; i <= M; i ++) {
        fscanf(fi, "%d%d", &ea[i], &eb[i]);
        da[ea[i]] ++, db[eb[i]] ++;
    }
    fclose(fi);
    for (int i = 1; i <= A; i ++) {
        D = D < da[i] ? da[i] : D;
    }
    for (int i = 1; i <= B; i ++) {
        D = D < db[i] ? db[i] : D;
    }

    full_score = atoi(argv[4]);
    fs = fopen(argv[5], "w");
    fr = fopen(argv[6], "w");

    FILE *fo = fopen(argv[2], "r");
    if (fo == NULL) {
        judge_exit(0, "找不到输出文件");
    }
    if (fscanf(fo, "%d", &K) != 1) {
        judge_exit(0, "第一行格式错误");
    }
    if (K != D) {
        judge_exit(0, "第一行答案错误");
    }
    for (int i = 1; i <= M; i ++) {
        int u = ea[i], v = eb[i], c = 0;
        if (fscanf(fo, "%d", &c) != 1) {
            judge_exit(0, "第二行格式错误");
        }
        if (c < 1 || c > K) {
            judge_exit(0, "染色编号越界");
        }
        if (ca[u][c] || cb[v][c]) {
            judge_exit(0, "方案错误");
        }
        ca[u][c] = 1, cb[v][c] = 1;
    }
    static char buf[1 << 20];
    if (fscanf(fo, "%s", buf) == 1 && strlen(buf) > 0) {
        judge_exit(0, "选手输出多余内容");
    }
    judge_exit(full_score, "正确");
    return 0;
}