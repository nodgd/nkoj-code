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
int a[MAX_N], b[MAX_N], c[MAX_N], f[MAX_N];

bool solve() {
    int t = 0;
    for (int i = 1; i <= N; i ++) a[i] = f[i] = 0;
    for (int i = 1, j, k; i <= N; i ++) {
        if (a[i]) continue;
        for (j = i, k = 1; (a[j] = 1, j = b[c[j]]) != i; k ++);
        if (k & 1) continue;
        f[k] ^= 2, t += f[k] - 1;
    }
    return !t;
}

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    // fans = fopen(argv[3], "r");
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
        
        if (!solve()) {
            if (fscanf(fout, "%d", &a[0]) != 1 || a[0] != -1) {
                sprintf(buf, "line %d, expect -1", tid);
                quitf(0, buf);
            }
        } else {
            for (int i = 1; i <= N; i ++) {
                if (fscanf(fout, "%d", &a[i]) != 1 || a[i] < 1 || a[i] > N || f[a[i]]) {
                    sprintf(buf, "line %d, expect permutation", tid);
                    quitf(0, buf);
                }
                f[a[i]] = 1;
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