#include <bits/stdc++.h>

using namespace std;

FILE *fin, *fout, *fsco, *frep;
int full_score;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    exit(0);
}

const int MAX_N = 1000000 + 5;

int N, M, K;
int a[MAX_N];

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    fscanf(fin, "%d%d%d", &N, &M, &K);
    K = K ? (7 * M + 7) / 8 : (M + 1) / 2;
    for (int i = 1; i <= N; i ++) {
        if (fscanf(fout, "%d", &a[i]) != 1 || 
            a[i] < 0 || a[i] > 1) {
            quitf(0, "read ans[i] failed, expect in [0,1]");
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }

    int cnt = 0;
    for (int i = 1; i <= M; i ++) {
        int u, v, w, x, y, z, t;
        fscanf(fin, "%d%d%d%d%d%d", &u, &v, &w, &x, &y, &z);
        t = (a[u] == x) || (a[v] == y) || (a[w] == z);
        cnt += t;
    }
    if (cnt < K) {
        sprintf(buf, "M=%d, cnt=%d, expect %d", M, cnt, K);
        quitf(0, buf);
    }
    quitf(full_score, "ok");
    return 0;
}