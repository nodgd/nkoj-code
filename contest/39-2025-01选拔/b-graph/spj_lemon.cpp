#include <bits/stdc++.h>

using namespace std;

FILE *fin, *fout, *fans, *fsco, *frep;
int full_score;
char buf[1 << 20], buff[1 << 10];
void quitf(int sco, const char* rep) {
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

    fscanf(fans, "%s", buff);
    if (fscanf(fout, "%s", buf) != 1) {
        quitf(0, "invalid output, line 1");
    }
    if (strcmp(buf, buff)) {
        quitf(0, "wrong answer, line 1");
    }
    if (strcmp(buf, "Yes") == 0) {
        int x, y;
        while (fscanf(fans, "%d", &x) == 1) {
            if (fscanf(fout, "%d", &y) != 1) {
                quitf(full_score / 2, "invalid output, line 2");
            }
            if (x != y) {
                quitf(full_score / 2, "wrong answer, line 2");
            }
        }
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(full_score / 2, "invalid outout, line 2");
    }
    quitf(full_score, "ok");
    return 0;
}