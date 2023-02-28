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

int T, N, M;
int col[MAX_N][MAX_N], vis[MAX_N][MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }
    
    fscanf(fin, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d", &N);
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                fscanf(fin, "%d", &col[i][j]);
                vis[i][j] = 0;
            }
        }
        if (fscanf(fout, "%d", &M) != 1 || M < 0 || M > N * N / 2) {
            quitf(0, "wrong answer M");
        }
        for (int i = 1; i <= M; i ++) {
            int a, b, c, d, t;
            if (fscanf(fout, "%d%d%d%d", &a, &b, &c, &d) != 4 ||
                a < 1 || a > N || b < 1 || b > N || vis[a][b] ||
                c < 1 || c > N || d < 1 || d > N || vis[c][d]) {
                quitf(0, "wrong answer a,b,c,d");
            }
            t = col[a][b];
            col[a][b] = col[c][d];
            col[c][d] = t;
            vis[a][b] = 1;
            vis[c][d] = 1;
        }

        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                if (col[i][j] < 0 || col[i][j] > N || vis[i][col[i][j]] == 2) {
                    quitf(0, "wrong answer, plan");
                }
                vis[i][col[i][j]] = 2;
            }
        }
    }

    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "accepted");
    return 0;
}