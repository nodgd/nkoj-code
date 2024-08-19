#include <cstdio>
#include <cstdlib>
#include <cstdlib>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 1 << 11 | 5;

int n, N, M;
char a[MAX_N][MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d\n", &n);
    N = 1 << n;
    for (int i = 0; i < N; i ++) {
        fscanf(fin, "%[^\n]\n", buf);
        for (int j = 0; j < N; j ++) {
            a[i][j] = buf[j << 1];
        }
    }
    fclose(fin);

    if (fscanf(fout, "%d", &M) != 1 || M < 0 || M > N * N) {
        quitf(0, "invalid output, expect number of operation");
    }
    for (int i = 1; i <= M; i ++) {
        int x, y;
        if (fscanf(fout, "%d%d", &x, &y) != 2 || 
            x < 0 || x >= N || y < 0 || y >= N) {
            quitf(0, "invalid output, expect axis (x,y)");
        }
        a[x][y] ^= 1;
        a[x][y - 1 & N - 1] ^= 1;
        a[x][y + 1 & N - 1] ^= 1;
        a[x - 1 & N - 1][y] ^= 1;
        a[x + 1 & N - 1][y] ^= 1;
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }

    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < N; j ++) {
            if (a[i][j] != '0') {
                quitf(0, "wrong answer, final");
            }
        }
    }
    quitf(1, "ok");
    return 0;
}