#include <bits/stdc++.h>

using namespace std;

FILE *fin, *fout, *fans, *fsco, *frep;
int full_score;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    exit(0);
}

int main(int argc, const char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    fans = fopen(argv[3], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");
    if (!fin || !fout || !fans) {
        quitf(0, "file error");
    }

    int T, cnt1 = 0, cnt2 = 0;
    int out1, ans1;
    double out2, ans2;
    fscanf(fin, "%d", &T);
    for (int i = 1; i <= T; i ++) {
        fscanf(fans, "%d %lf\n", &ans1, &ans2);
        if (fscanf(fout, "%d %lf\n", &out1, &out2) != 2) {
            quitf(0, "invalid output");
        }
        cnt1 += out1 == ans1;
        cnt2 += abs(out2 - ans2) <= 1e-4;
    }
    if (fscanf(fans, "%s", buf) != -1) {
        quitf(0, "extra output");
    }

    int sco = 0;
    if (cnt1 == T) sco += full_score >> 1;
    if (cnt2 == T) sco += full_score >> 1;
    sprintf(buf, "T=%d, cnt1=%d, cnt2=%d\nfull_score=%d, score=%d", T, cnt1, cnt2, full_score, sco);
    quitf(full_score, buf);
    return 0;
}