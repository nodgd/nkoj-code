#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;

int N, ans;
char a[MAX_N][MAX_N], b[MAX_N];
int full_score;
FILE *fin, *fout, *fans, *fsco, * frep;

void judge_exit(int sco, const char *rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    exit(0);
}
void modify(int x, int y) {
    static const int t = '#' ^ '.';
    a[x][y] ^= t;
    if (x > 0) a[x - 1][y] ^= t;
    if (y > 0) a[x][y - 1] ^= t;
    if (x + 1 < N) a[x + 1][y] ^= t;
    if (y + 1 < N) a[x][y + 1] ^= t;
}
int main(int argc, char** argv) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    fans = fopen(argv[3], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    fscanf(fin, "%d", &N);
    for (int i = 0; i < N; i ++) {
        fscanf(fin, "%s", a[i]);
    }

    fscanf(fans, "%d", &ans);
    if (ans == 0) {
        if (fscanf(fout, "%[^\n]", b) != 1 || string(b) != string("No solution")) {
            judge_exit(0, "expect 'No solution' but wrong answer");
        }
        if (fscanf(fout, "%s", b) == 1) {
            judge_exit(0, "extra output");
        }
        judge_exit(full_score, "ok, 'No solution'");
    }

    for (int i = 0; i < N; i ++) {
        if (fscanf(fout, "%s", b) != 1 || strlen(b) != N) {
            string rep = "format error line " + to_string(i);
            judge_exit(0, rep.c_str());
        }
        for (int j = 0; j < N; j ++) {
            if (b[j] == '#') {
                modify(i, j);
            }
        }
    }
    if (fscanf(fout, "%s", b) == 1) {
        judge_exit(0, "extra output");
    }

    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < N; j ++) {
            if (a[i][j] == '#') {
                string rep = "wrong at res[" + to_string(i) + "][" + to_string(j) + "]";
                judge_exit(0, rep.c_str());
            }
        }
    }
    judge_exit(full_score, "ok, accepted");
    return 0;
}