#include <bits/stdc++.h>

using namespace std;

FILE *fin, *fout, *fans, *fsco, *frep;
int full_score;
char buf[1 << 20];

void judge_exit(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    exit(0);
}

const int MAX_N = 300 + 5;
const int A = 1e6;

int T, N, M;
int b[MAX_N][MAX_N], a[MAX_N][MAX_N];

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    fans = fopen(argv[3], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    fscanf(fin, "%d", &T);
    for (int t = 1; t <= T; t ++) {
        fscanf(fin, "%d%d", &N, &M);
        for (int i = 1; i < N; i ++) {
            for (int j = 1; j < M; j ++) {
                fscanf(fin, "%d", &b[i][j]);
            }
        }
        static char sa[100], so[100];
        fscanf(fans, "%s\n", sa);
        if (fscanf(fout, "%s\n", so) != 1 || strcmp(sa, so)) {
            sprintf(buf, "Case %d: expect '%s' but find '%s'", t, sa, so);
            judge_exit(0, buf);
        }
        if (strcmp(sa, "YES") == 0) {
            for (int i = 1; i <= N; i ++) {
                fscanf(fans, "%[^\n]\n", buf);
                for (int j = 1; j <= M; j ++) {
                    if (fscanf(fout, "%d", &a[i][j]) != 1) {
                        sprintf(buf, "Case %d: a[%d][%d] not found", t, i, j);
                        judge_exit(0, buf);
                    }
                    if (a[i][j] < 0 || a[i][j] > A) {
                        sprintf(buf, "Case %d: a[%d][%d]=%d out of range", t, i, j, a[i][j]);
                        judge_exit(0, buf);
                    }
                }
            }
            for (int i = 1; i < N; i ++) {
                for (int j = 1; j < M; j ++) {
                    int s = a[i][j] + a[i][j + 1] + a[i + 1][j] + a[i + 1][j + 1];
                    if (s != b[i][j]) {
                        sprintf(buf, "Case %d: i=%d,j=%d sum=%d but expect %d\n", t, i, j, b[i][j], s);
                        judge_exit(0, buf);
                    }
                }
            }
        }
    }
    if (fscanf(fout, "%s", buf) == 1) {
        judge_exit(0, "extra output");
    }
    judge_exit(full_score, "ok");
    return 0;
}