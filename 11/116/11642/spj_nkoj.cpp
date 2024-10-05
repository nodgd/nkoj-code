#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 500 + 5;
const int MAX_M = 500 * 499 / 2 + 5;

int N, M;
int fath[MAX_N], ex[MAX_M], ey[MAX_M];
char e[MAX_N][MAX_N];

int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}
int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &N);
    M = N * (N - 1) / 2;
    for (int i = 0; i < M; i ++) {
        if (fscanf(fout, "%d%d", &ex[i], &ey[i]) != 2 ||
            ex[i] < 1 || ex[i] > N || ey[i] < 1 || ey[i] > N || 
            ex[i] == ey[i] || e[ex[i]][ey[i]]) {
            quitf(0, "invalid output, read edge");
        }
        e[ex[i]][ey[i]] = 1, e[ey[i]][ex[i]] = 1;
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }

    for (int k = 0; k < M; k ++) {
        for (int i = 1; i <= N; i ++) {
            fath[i] = i;
        }
        for (int i = 0; i < N - 1; i ++) {
            int x = get_fath(ex[(k + i) % M]);
            int y = get_fath(ey[(k + i) % M]);
            if (x == y) {
                quitf(0, "wrong answer, not tree");
            }
            fath[x] = y;
        }
    }
    quitf(1, "ok");
    return 0;
}