#include <bits/stdc++.h>

using namespace std;

FILE *fin, *fout, *fans, *fsco, *frep;
int T, P, full_score;

void judge_exit(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    exit(0);
}

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    fans = fopen(argv[3], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    fscanf(fin, "%d%d", &T, &P);
    fclose(fin);

    int ok[3] = {1, 1, 1}, x[3], y[3];
    for (int i = 1; i <= T; i ++) {
        for (int j = 0; j < 3; j ++) {
            if (fscanf(fout, "%d", &x[j]) != 1 || x[j] < 0 || x[j] >= P) {
                judge_exit(0, "wrong format");
            }
            fscanf(fans, "%d", &y[j]);
            ok[j] &= x[j] == y[j];
        }
    }
    char buf[1 << 20];
    if (fscanf(fout, "%s", buf) == 1) {
        judge_exit(0, "extra output");
    }
    int sco = full_score * (0.2 * ok[0] + 0.4 * ok[1] + 0.4 * ok[2]);
    sprintf(buf, "ok={%d,%d,%d}", ok[0], ok[1], ok[2]);
    judge_exit(sco, buf);
    return 0;
}