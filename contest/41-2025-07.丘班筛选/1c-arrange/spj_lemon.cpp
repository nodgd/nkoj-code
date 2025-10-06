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

const int MAX_N = 100000 + 5;

int T, N;
int a[MAX_N], b[MAX_N], c[MAX_N], v[MAX_N];

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    fans = fopen(argv[3], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    fscanf(fin, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d", &N);
        for (int i = 1; i <= N; i ++) {
            fscanf(fin, "%d", &b[i]);
        }
        for (int i = 1; i <= N; i ++) {
            fscanf(fin, "%d", &c[i]);
        }
        fscanf(fans, "%d", &a[1]);
        if (a[1] == -1) {
            if (fscanf(fout, "%d", &a[0]) != 1 || a[0] != -1) {
                sprintf(buf, "line %d, expect -1", tid);
                quitf(0, buf);
            }
        } else {
            for (int i = 2; i <= N; i ++) {
                fscanf(fans, "%d", &a[i]);
            }
            for (int i = 1; i <= N; i ++) {
                if (fscanf(fout, "%d", &a[i]) != 1 || a[i] < 1 || a[i] > N || v[a[i]] == tid) {
                    sprintf(buf, "line %d, expect permutation", tid);
                    quitf(0, buf);
                }
                v[a[i]] = tid;
            }
            for (int i = 1; i <= N; i ++) {
                if (a[b[a[i]]] != c[i]) {
                    sprintf(buf, "line %d, wrong answer", tid);
                    quitf(0, buf);
                }
            }
        }
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }
    quitf(full_score, "ok");
    return 0;
}