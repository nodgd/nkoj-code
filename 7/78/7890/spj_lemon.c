#include <stdio.h>
#include <stdlib.h>

#define MAX_N 200005

int N, a[MAX_N];
int A, B;
int K;
long long ans, user_ans;

FILE *fin, *fout, *fans, *fsco, *frep;
int full_score;
char buf[1000];

void judge_exit(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    exit(0);
}

int main(int argc, char** argv) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    fans = fopen(argv[3], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");
    int score = 0;
    
    fscanf(fin, "%d", &N);
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%d", &a[i]);
    }
    fscanf(fin, "%d%d", &A, &B);
    fclose(fin);

    fscanf(fans, "%lld", &ans);
    fclose(fans);
    
    if (fscanf(fout, "%lld", &user_ans) != 1 || user_ans != ans) {
        judge_exit(0, "wrong answer at line 1");
    }
    score = full_score / 5;
    if (fscanf(fout, "%d", &K) != 1 || K < 0 || K > 4e6) {
        judge_exit(score, "wrong answer at line 2");
    }
    user_ans = 0;
    for (int i = 1, x, y, t; i <= K; i ++) {
        if (fscanf(fout, "%d%d", &x, &y) != 2 || x < 1 || x > N || y < 1 || y > N || x == y) {
            sprintf(buf, "wrong answer at line %d", i + 2);
            judge_exit(score, buf);
        }
        user_ans += A * abs(x - y) + B;
        t = a[x], a[x] = a[y], a[y] = t;
    }
    if (fscanf(fout, "%s", buf) != -1) {
        judge_exit(score, "extra output");
    }
    if (user_ans != ans) {
        judge_exit(score, "the cost of method != line 1");
    }
    for (int i = 1; i < N; i ++) {
        if (a[i] > a[i + 1]) {
            judge_exit(score, "sort failed");
        }
    }
    score = full_score;
    judge_exit(score, "ok");
    return 0;
}