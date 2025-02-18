#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <bitset>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 500 + 5;
typedef bitset<MAX_N> Bitset;

int N, W, a[MAX_N];
Bitset f[MAX_N], g[MAX_N], m[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &N);
    for (int i = 0; i < N; i ++) {
        fscanf(fin, "%d", &a[i]);
        f[i].set(i);
    }

    if (fscanf(fout, "%d", &W) != 1 || W < 0 || W > 60) {
        quitf(0, "invalid output, read W");
    }
    for (int w = 1; w <= W; w ++) {
        for (int i = 0; i < N; i ++) {
            if (fscanf(fout, "%s", buf) != 1 || strlen(buf) != N) {
                quitf(0, "invalid output, read line of matrix");
            }
            m[i].reset();
            for (int j = 0; j < N; j ++) {
                if (buf[j] < '0' || buf[j] > '1') {
                    quitf(0, "invalid output, line of matrix not in [0-1]");
                }
                if (buf[j] == '1') {
                    if ((w & 1) && j < i) {
                        quitf(0, "invalid output, w&1 but not upper-trangular-matrix");
                    }
                    if ((~w & 1) && j > i) {
                        quitf(0, "invalid output, ~w&1 but not lower-trangular-matrix");
                    }
                    m[i].set(j);
                }
            }
        }
        for (int i = 0; i < N; i ++) {
            for (int j = 0; j < N; j ++) {
                if (f[i][j]) g[i] ^= m[j];
            }
        }
        for (int i = 0; i < N; i ++) {
            f[i] = g[i];
            g[i].reset();
        }
    }
    for (int i = 0; i < N; i ++) {
        int j = a[i];
        if (f[j].count() != 1 || f[j]._Find_first() != i) {
            quitf(0, "wrong answer, bad scheme");
        }
    }

    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }
    double sco = 1 - 0.5 * log10(max(W, 3) / 3);
    quitf(sco, "ok");
    return 0;
}