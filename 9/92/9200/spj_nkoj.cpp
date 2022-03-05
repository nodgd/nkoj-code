#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

using namespace std;

char buf[1 << 20];
void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    exit(0);
}

const int A_MIN = 1, A_MAX = 1e9;
const int MAX_N = 100000 + 5;

int N, M, a[MAX_N];

int main() {
    FILE *fin = fopen("input.txt", "r");
    FILE *fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        judge_exit(0, "file error");
    }

    fscanf(fin, "%d%d", &N, &M);

    if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "YES")) {
        judge_exit(0, "expect 'YES'");
    }
    for (int i = 1; i <= N; i ++) {
        if (fscanf(fout, "%d", &a[i]) != 1 || a[i] < A_MIN || a[i] > A_MAX) {
            judge_exit(0, "invalid output");
        }
    }
    if (fscanf(fout, "%s", buf) == 1) {
        judge_exit(0, "extra output");
    }

    for (int i = 1; i <= M; i ++) {
        int p[3], x;
        fscanf(fin, "%d%d%d%d", &p[0], &p[1], &p[2], &x);
        for (int j = 0; j < 3; j ++) {
            p[j] = a[p[j]];
        }
        sort(p, p + 3);
        if (p[1] != x) {
            judge_exit(0, "wrong answer");
        }
    }
    judge_exit(1, "ok");
    return 0;
}