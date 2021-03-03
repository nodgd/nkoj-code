#include <stdio.h>
#include <stdlib.h>

#define MAX_N 200005

int N, a[MAX_N], b[MAX_N];
int A, B;
int K;
long long ans, user_ans;

FILE *fin, *fout;
char buf[1000];

void judge_exit(double sco, const char* rep) {
    printf("%.2lf\n", sco);
    exit(0);
}

void quick_sort(int l, int r) {
    int i = l, j = r, m = b[l + r >> 1], t;
    while (i <= j) {
        for (; a[b[i]] < a[m]; i ++);
        for (; a[m] < a[b[j]]; j --);
        if (i <= j) {
            t = b[i], b[i] = b[j], b[j] = t;
            i ++, j --;
        }
    }
    if (l < j) quick_sort(l, j);
    if (i < r) quick_sort(i, r);
}

int main(int argc, char** argv) {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    double score = 0;
    
    fscanf(fin, "%d", &N);
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%d", &a[i]);
        b[i] = i;
    }
    fscanf(fin, "%d%d", &A, &B);
    fclose(fin);

    quick_sort(1, N);
    for (int i = 1; i <= N; i ++) {
        if (b[i] < i) {
            ans += (i - b[i]) * A;
        }
    }
    ans += N * B;
    for (int i = 1, j, t; i <= N; i ++) {
        if (!b[j = i]) continue;
        ans -= B;
        do t = b[j], b[j] = 0, j = t;
        while (j != i);
    }
    
    if (fscanf(fout, "%lld", &user_ans) != 1 || user_ans != ans) {
        judge_exit(0, "wrong answer at line 1");
    }
    score = 0.2;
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
    score = 1;
    judge_exit(score, "ok");
    return 0;
}