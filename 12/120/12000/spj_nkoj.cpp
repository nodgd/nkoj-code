#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

using namespace std;

FILE *fin, *fout;
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 500 + 5;
const int MAX_M = 2023 + 5;

int N, W, M;
struct Edge {
    int x, y, b;
} e[MAX_M];
int mb[MAX_N][MAX_N];
int mc[MAX_N][MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d%d", &N, &W);
    if (fscanf(fout, "%d", &M) != 1 ||
        M < 0 || M > 2023) {
        quitf(0, "invalid output, read M");
    }
    for (int i = 0; i < M; i ++) {
        int x, y, b;
        if (fscanf(fout, "%d%d%d", &x, &y, &b) != 3 ||
            x < 0 || x >= N || y < 0 || y >= N || x == y || b < 0 || b > W) {
            quitf(0, "invalid output, read edge");
        }
        mb[x][y] = max(mb[x][y], b);
        mb[y][x] = max(mb[y][x], b);
        mc[x][y] = max(mc[x][y], W - b);
        mc[y][x] = max(mc[y][x], W - b);
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }

    for (int k = 0; k < N; k ++) {
        for (int i = 0; i < N; i ++) {
            for (int j = 0; j < N; j ++) {
                mb[i][j] = max(mb[i][j], min(mb[i][k], mb[k][j]));
                mc[i][j] = max(mc[i][j], min(mc[i][k], mc[k][j]));
            }
        }
    }
    for (int i = 0; i < N; i ++) {
        for (int j = 0, c; j < i; j ++) {
            fscanf(fin, "%d", &c);
            if (mc[i][j] != c) {
                quitf(0, "wrong answer, c");
            }
        }
    }
    for (int i = 0; i < N; i ++) {
        for (int j = 0, b; j < i; j ++) {
            fscanf(fin, "%d", &b);
            if (mb[i][j] != b) {
                quitf(0, "wrong answer, b");
            }
        }
    }
    quitf(1, "ok");
    return 0;
}