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

const int MAX_N = 50 + 5;

int T, N, M, Kans, K;
int a[MAX_N][MAX_N], vis[MAX_N];

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    fans = fopen(argv[3], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    fscanf(fin, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d%d", &N, &M);
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= M; j ++) {
                fscanf(fin, "%d", &a[i][j]);
            }
        }
        
        fscanf(fans, "%d", &Kans);
        if (fscanf(fout, "%d", &K) != 1) {
            sprintf(buf, "Case %d: invalid output K", tid);
            quitf(0, buf);
        }
        if (Kans == -1) {
            if (K != -1) {
                sprintf(buf, "Case %d: wrong answer, expect -1", tid);
                quitf(0, buf);
            }
        } else {
            if (K == -1) {
                sprintf(buf, "Case %d: wrong answer, expect not -1", tid);
                quitf(0, buf);
            }
            int Kmax = (N + 3) * (M + 3);
            if (K < 0 || K > Kmax) {
                sprintf(buf, "Case %d: wrong answer, K=%d out of range [0,%d]", tid, K, Kmax);
            }

            for (int i = 1; i <= K; i ++) {
                int x1, y1, x2, y2;
                if (fscanf(fout, "%d%d%d%d", &x1, &y1, &x2, &y2) != 4 ||
                    x1 < 1 || x1 > N || x2 < 1 || x2 > N ||
                    y1 < 1 || y1 > M || y2 < 1 || y2 > M ||
                    x1 == x2 || y1 == y2) {
                    sprintf(buf, "Case %d: invalid output, line %d", tid, i);
                    quitf(0, buf);
                }
                swap(a[x1][y1], a[x2][y1]);
                swap(a[x1][y2], a[x2][y2]);
            }
            for (int i = 1; i <= N; i ++) {
                for (int j = 1; j <= M; j ++) {
                    if (a[i][j] != i) {
                        sprintf(buf, "Case %d: wrong answer", tid);
                        quitf(0, buf);
                    }
                }
            }

            for (int i = 1; i <= Kans; i ++) {
                int x1, y1, x2, y2;
                fscanf(fans, "%d%d%d%d", &x1, &y1, &x2, &y2);
            }
        }
    }
    
    quitf(full_score, "ok");
    return 0;
}