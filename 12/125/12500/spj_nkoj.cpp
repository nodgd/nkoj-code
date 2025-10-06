#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

typedef double f64;
const f64 EPS = 1e-6;
const int MAX_N = 1000000 + 5;

f64 v[MAX_N][3];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    int T, N;
    fscanf(fin, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d", &N);
        if (N <= 3 || N == 5) {
            if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "-1")) {
                quitf(0, "wrong answer, expect -1");
            }
        } else {
            for (int i = 1; i <= N; i ++) {
                if (fscanf(fout, "%lf%lf%lf", &v[i][0], &v[i][1], &v[i][2]) != 3) {
                    quitf(0, "read vector3d failed");
                }
                if (i > 2) continue;
                v[N + i][0] = v[i][0];
                v[N + i][1] = v[i][1];
                v[N + i][2] = v[i][2];
            }
            for (int i = 1; i <= N; i ++) {
                auto a = v[i], b = v[i + 1], c = v[i + 2];
                f64 t = (b[0] - a[0]) * (b[0] - a[0]) + 
                        (b[1] - a[1]) * (b[1] - a[1]) +
                        (b[2] - a[2]) * (b[2] - a[2]);
                t = sqrt(t);
                if (t < 1 - EPS || t > 1 + EPS) {
                    quitf(0, "wrong answer, dis!=1");
                }
                t = (b[0] - a[0]) * (c[0] - b[0]) +
                    (b[1] - a[1]) * (c[1] - b[1]) +
                    (b[2] - a[2]) * (c[2] - b[2]);
                if (t < -EPS || t > EPS) {
                    quitf(0, "wrong anwer, dot!=0");
                }
            }
            if (fscanf(fout, "%s", buf) != 1 || 
                N == 4 && strcmp(buf, "1") ||
                N >= 6 && strcmp(buf, "inf")) {
                quitf(0, "wrong answer, number of scheme");
            }
        }
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}