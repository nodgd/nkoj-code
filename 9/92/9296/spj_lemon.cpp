#include <bits/stdc++.h>

using namespace std;

FILE *fin, *fout, *fsco, *frep;
int full_score;
void judge_exit(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    exit(0);
}

const int MAX_N = 500000 + 5;
const int MAX_M = 1000000 + 5;

int N, M;
int s[MAX_N];
char d[MAX_M << 2];

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    // fans = fopen(argv[3], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    if (!fin || !fout) {
        judge_exit(0, "file error");
    }
    fscanf(fin, "%d%d", &N, &M);
    if (fscanf(fout, "%s", d) != 1) {
        judge_exit(0, "output not found");
    }
    if (strlen(d) != M) {
        judge_exit(0, "length != m");
    }
    for (int i = 0; i < M; i ++) {
        if (d[i] < '0' || d[i] > '1') {
            judge_exit(0, "must be 0 or 1");
        }
    }
    for (int i = 0; i < M; i ++) {
        int x, y, z;
        fscanf(fin, "%d%d%d", &x, &y, &z);
        if (d[i] == '1') swap(x, y);
        s[x] += z, s[y] -= z;
    }
    for (int i = 1; i <= N; i ++) {
        if (abs(s[i]) != 1) {
            judge_exit(0, "wrong answer");
        }
    }
    if (fscanf(fout, "%s", d) != -1) {
        judge_exit(0, "extra output");
    }
    judge_exit(full_score, "ok");
    return 0;
}