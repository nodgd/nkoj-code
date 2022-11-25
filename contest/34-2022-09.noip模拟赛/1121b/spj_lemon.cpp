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

int main(int argc, char* argv[]) {
    fout = fopen(argv[2], "r");
    fans = fopen(argv[3], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    int sco = 0, x, y;
    for (int i = 1; fscanf(fans, "%d", &x) == 1; i ++) {
        if (fscanf(fout, "%d", &y) != 1 || x != y) {
            judge_exit(sco, "wrong answer");
        }
        if (i == 1) sco = full_score * 0.4;
    }
    if (fscanf(fout, "%s", buf) != -1) {
        judge_exit(sco, "wrong answer");
    }
    judge_exit(full_score, "ok");
    return 0;
}