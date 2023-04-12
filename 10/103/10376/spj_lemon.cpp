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

const int MAX_N = 10000 + 5;

int N, M, Q, Ans;
int v[MAX_N];

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    fans = fopen(argv[3], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    fscanf(fin, "%d%d%d", &N, &M, &Q);
    fscanf(fans, "%d", &Ans);
    if (Ans == -1) {
        if (fscanf(fout, "%d", &v[1]) != 1 || v[1] != -1) {
            quitf(0, "wrong answer, expect -1");
        }
    } else {
        for (int i = 1; i <= N; i ++) {
            if (fscanf(fout, "%d", &v[i]) != 1) {
                quitf(0, "invalid output");
            }
            if (v[i] < 0 || v[i] > M) {
                sprintf(buf, "v[%d]=%d, expect in range [%d,%d]", i, v[i], 0, M);
                quitf(0, buf);
            }
        }
        for (int i = 1; i <= Q; i ++) {
            int a, b, t, l, r;
            fscanf(fin, "%d%d%d%d", &a, &b, &l, &r);
            t = v[a] + v[b];
            if (t < l || t > r) {
                sprintf(buf, "v[%d]+v[%d]=%d, expect in range [%d,%d]", a, b, t, l, r);
            }
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(full_score, "ok");
    return 0;
}