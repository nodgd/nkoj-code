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

const int MAX_N = 500000 + 5;

int N, px[MAX_N], py[MAX_N];

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    fans = fopen(argv[3], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    fscanf(fin, "%d", &N);

    int Ans = 0, ans = 0;
    for (int i = 0; i <= N; i ++) {
        int x, y;
        fscanf(fans, "%d%d", &x, &y);
        Ans = max(Ans, max(x, y));
    }

    for (int i = 0; i <= N; i ++) {
        if (fscanf(fout, "%d%d", &px[i], &py[i]) != 2) {
            quitf(0, "read (x,y) failed");
        }
        if (px[i] > Ans || py[i] > Ans) {
            quitf(0, "invalid from x<ans && y<ans");
        }
        ans = max(ans, max(px[i], py[i]));
        if (i >= 1 && (px[i - 1] >= px[i] || py[i - 1] <= py[i])) {
            quitf(0, "invalid from x[i-1]<x[i] && y[i-1]>y[i]");
        }
        if (i >= 2 && 
            1ll * (px[i] - px[i - 1]) * (py[i - 1] - py[i - 2]) - 
            1ll * (px[i - 1] - px[i - 2]) * (py[i] - py[i - 1]) <= 0) {
            quitf(0, "invalid from k[i-1]>k[i]");
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(full_score, ans == Ans ? "ok" : "best");
    return 0;
}