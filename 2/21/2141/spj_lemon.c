#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_N 200005

int N, M;
long long K;
char s[MAX_N], so[MAX_N], sa[MAX_N];

int main(int argc, char* argv[]) {
    FILE* fi = fopen(argv[1], "r");
    fscanf(fi, "%s%d%lld", s + 1, &M, &K);
    N = strlen(s + 1);
    fclose(fi);

    FILE* fo = fopen(argv[2], "r");
    FILE* fa = fopen(argv[3], "r");
    int ac_score = 0;
    sscanf(argv[4], "%d", &ac_score);
    FILE* fs = fopen(argv[5], "w");
    FILE* fr = fopen(argv[6], "w");

    //task1
    int score_1 = ac_score >> 1;
    for (int i = 1; i <= M; i ++) {
        long long o, a;
        fscanf(fa, "%lld", &a);
        if (fscanf(fo, "%lld", &o) != 1) {
            fprintf(fs, "0\n");
            fprintf(fr, "输出格式错误");
            return 0;
        }
        if (o != a) {
            score_1 = 0;
        }
    }

    //task2
    int score_2 = ac_score >> 1;
    if (1) {
        long long o, a;
        fscanf(fa, "%lld%s", &a, sa);
        if (fscanf(fo, "%lld%s", &o, so) != 2) {
            fprintf(fs, "0\n");
            fprintf(fr, "输出格式错误");
            return 0;
        }
        if (o != a || strcmp(so, sa)) {
            score_2 = 0;
        }
    }

    fprintf(fs, "%d\n", score_1 + score_2);
    fprintf(fr, "%d + %d\n", score_1, score_2);
    return 0;
}