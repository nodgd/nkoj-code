#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(double sco, const char* rep) {
    printf("%.15lf\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 256 + 5;
const int Q_20 = 32640;
const int Q_30 = 2750;
const int Q_45 = 550;
const int Q_60 = 400;

int Sub, T, N, D;
int Ans, L, Q, Qmax;
int edge[MAX_N][MAX_N];

int solve() {
    static int na, nb, a[MAX_N], b[MAX_N];
    na = nb = 0;
    for (int i = 0; i < N; i ++) {
        if (!na || edge[a[na]][i] == 1) {
            a[++ na] = i;
        } else if (!nb || edge[b[nb]][i] == 1) {
            b[++ nb] = i;
        } else {
            for (; nb; nb --) a[++ na] = b[nb];
            b[++ nb] = i;
        }
    }
    for (int i = 1; i <= na; i ++) {
        for (int j = 1; j <= nb; j ++) {
            if (edge[a[i]][b[j]] == 1) return N;
        }
    }
    return na > nb ? na : nb;
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%s%d", &buf, &T);
    if (strcmp(buf, "D3") == 0) {
        Sub = 1;
    } else if (strcmp(buf, "D2") == 0) {
        Sub = 2;
    } else if (strcmp(buf, "D1Half") == 0) {
        Sub = 3;
    } else {
        Sub = 4;
    }
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d%d", &N, &D);
        for (int i = 1; i < N; i ++) {
            for (int j = 0; j < i; j ++) {
                fscanf(fin, "%d", &edge[i][j]);
                edge[j][i] = edge[i][j];
            }
        }
        Ans = solve();

        if (fscanf(fout, "%d", &L) != 1) {
            quitf(0, "invalid output, L");
        }
        if (Sub == 3) {
            if (L < Ans + 1 >> 1) {
                quitf(0, "wrong answer, L < ceil(Ans / 2)");
            }
        } else {
            if (L != Ans) {
                quitf(0, "wrong answer, L != ans");
            }
        }

        static int t[MAX_N], vis[MAX_N];
        for (int i = 0; i < N; i ++) vis[i] = 0;
        for (int i = 0; i < L; i ++) {
            if (fscanf(fout, "%d", &t[i]) != 1 ||
                t[i] < 0 || t[i] >= N || vis[t[i]] || 
                i && edge[t[i - 1]][t[i]] != 1) {
                quitf(0, "invalid output, t[0]~t[L-1]");
            }
            vis[t[i]] = 1;
        }
        if (fscanf(fout, "%d", &Q) != 1 || 
            Q < 0 || Q > Q_20 * 100) {
            quitf(0, "invalid output, Q");
        }
        Qmax = Qmax < Q ? Q : Qmax;
        if (Q > Q_20) {
            quitf(0, "call ask_connected too much times");
        }
    }
    if (fscanf(fout, "%d", &Q) != 1 || Q != Qmax) {
        quitf(0, "invalid output, Qmax");
    }
    
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    double sco = 1;
    if (Sub == 4) {
        if (Q > Q_30) {
            sco = 20.0 / 60;
        } else if (Q > Q_45) {
            sco = 30.0 / 60;
        } else if (Q > Q_60) {
            sco = 45.0 / 60;
        }
    }
    quitf(sco, "ok");
    return 0;
}