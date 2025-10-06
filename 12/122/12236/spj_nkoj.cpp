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

const int MAX_N = 50 + 5;
const int MAX_T = 100000 + 5;

int N, M, T;
int f[MAX_N][MAX_N];
int a[MAX_T];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d%d", &N, &M);
    for (int i = 1; i <= M; i ++) {
        int x, y;
        fscanf(fin, "%d%d", &x, &y);
        f[x][y] = 1;
        f[y][x] = -1;
    }
    
    if (fscanf(fout, "%d", &T) != 1 || T < 1 || T > 1e5) {
        quitf(0, "invalid output, T");
    }
    for (int i = 1; i <= T; i ++) {
        if (fscanf(fout, "%d", &a[i]) != 1 || a[i] < 1 || a[i] > N) {
            quitf(0, "invalid output, a[i]");
        }
    }
    int W = 1e9;
    for (int b = 1; b <= N; b ++) {
        int w = 0;
        for (int i = 1; i <= T; i ++) {
            w += f[a[i]][b];
        }
        W = W > w ? w : W;
    }

    if (W >= 0) {
        quitf(1, "Correct, W >= 0");
    } else if (W < -T) {
        quitf(0, "Too bad, W < -1");
    } else {
        double t = 1.0 * W / T + 1;
        int sco = t * t * t * t * t * 5 + 0.5;
        if (sco == 5) {
            sprintf(buf, "Correct, W=%.6lf", 1.0 * W / T);
        } else {
            sprintf(buf, "Not very good, W=%.6lf", 1.0 * W / T);
        }
        quitf(sco * 0.2, buf);
    }
    return 0;
}