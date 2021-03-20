#include <cstdio>
#include <cstdlib>

using namespace std;

const int MAX_N = 100000 + 15;

int K, N;
int rk[MAX_N], sa[MAX_N];
FILE *fin, *fout, *fsco, *frep;
int full_score;
char buf[1 << 20];

void judge_exit(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    exit(0);
}
int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    fscanf(fin, "%d", &K);
    fclose(fin);

    if (fscanf(fout, "%d", &N) != 1 || N != K + 1) {
        judge_exit(0, "wrong answer in line 1");
    }
    for (int i = 1; i <= N; i ++) {
        if (fscanf(fout, "%d", &rk[i]) != 1 || rk[i] < 1 || rk[i] > N || sa[rk[i]]) {
            judge_exit(full_score / 5, "wrong format in line 2");
        }
        sa[rk[i]] = i;
    }
    if (fscanf(fout, "%s", buf) != -1) {
        judge_exit(full_score / 5, "extra output");
    }
    for (int k = 1; k < N; k ++) {
        int i = sa[k], j = sa[k + 1];
        if (rk[i + 1] < rk[j + 1]) {
            judge_exit(full_score / 5, "wrong construction\n");
        }
    }
    judge_exit(full_score, "ok");
    return 0;
}
