#include <stdio.h>
#include <stdlib.h>

#define MAX_N 100005

int N, K, S;
int a[MAX_N];

void judge_exit(int score) {
    printf("%d\n", score);
    exit(0);
}

int main() {
    FILE* fi = fopen("INPUT.TXT", "r");
    fscanf(fi, "%d%d%d", &N, &K, &S);
    fclose(fi);

    FILE* fo = fopen("OUTPUT.TXT", "r");
    for (int i = 1; i <= N; i ++) {
        if (fscanf(fo, "%d", &a[i]) != 1 || a[i] < 1 || a[i] > 1000000000) {
            judge_exit(0);
        }
    }
    int cnt = 0, sum = 0;
    for (int i = 1, j = 1; i <= N; i ++) {
        for (sum += a[i]; j < i && sum > S; sum -= a[j ++]);
        cnt += sum == S;
    }
    judge_exit(cnt == K);
    return 0;
}