#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(double sco, const char* rep) {
    printf("%.2lf\n", sco);
    printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 100 + 5;
const int MAX_T = 1440 + 5;
const int INF32 = 1e9;

int N;
int d[MAX_N][MAX_N];
int T;
int a[MAX_N][MAX_T], b[MAX_N][MAX_T];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &N);
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < N; j ++) {
            d[i][j] = INF32;
        }
        d[i][i] = 0;
    }
    for (int i = 1; i < N; i ++) {
        int x, y;
        fscanf(fin, "%d%d", &x, &y);
        d[x][y] = d[y][x] = 1;
    }
    for (int k = 0; k < N; k ++) {
        for (int i = 0; i < N; i ++) {
            for (int j = 0; j < N; j ++) {
                if (d[i][j] > d[i][k] + d[k][j]) {
                    d[i][j] = d[i][k] + d[k][j];
                }
            }
        }
    }

    if (fscanf(fout, "%d", &T) != 1 || T < 0 || T > 1440) {
        quitf(0, "invalid output, read T");
    }
    for (int p = 0; p < 2; p ++) {
        for (int s = 0; s < N; s ++) {
            int x, y = s;
            (p ? b : a)[s][0] = s;
            for (int j = 1; j <= T; j ++, y = x) {
                if (fscanf(fout, "%d", &x) != 1 || x < 0 || x >= N) {
                    quitf(0, "invalid output, read x");
                }
                int d_lim = (j & 1) != p;
                if (d[x][y] > d_lim) {
                    sprintf(buf, "wrong answer, player=%d,start=%d,time=%d,move=%d->%d,dis>%d", p, s, j, y, x, d_lim);
                    quitf(0, buf);
                }
                (p ? b : a)[s][j] = x;
            }
        }
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }

    double S = 0;
    for (int x = 0; x < N; x ++) {
        for (int y = 0, j; y < N; y ++) {
            if (x == y) continue;
            for (j = 0; j <= T && a[x][j] != b[y][j]; j ++);
            if (j > T) {
                sprintf(buf, "wrong answer, start=%d,%d, cannot meet");
                quitf(0, buf);
            }
            double s = 1.0 * j / d[x][y];
            S = S < s ? s : S;
        }
    }
    sprintf(buf, "ok, S=%.10lf", S);
    if (S <= 15) quitf(1.00, buf);
    if (S <= 16) quitf(0.88, buf);
    if (S <= 17) quitf(0.84, buf);
    if (S <= 18) quitf(0.80, buf);
    if (S <= 19) quitf(0.76, buf);
    if (S <= 20) quitf(0.72, buf);
    if (S <= 25) quitf(0.68, buf);
    if (S <= 30) quitf(0.60, buf);
    if (S <= 40) quitf(0.48, buf);
    if (S <= 50) quitf(0.40, buf);
    if (S <= 100) quitf(0.32, buf);
    if (S <= 200) quitf(0.24, buf);
    if (S <= 1440) quitf(0.12, buf);
    quitf(0, buf);
    return 0;
}