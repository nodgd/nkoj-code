#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 100 + 5;

int T, N;
int cnt[MAX_N], deg[MAX_N][MAX_N << 1];


int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d", &N);
        if (fscanf(fout, "%s", buf) != 1) {
            quitf(0, "read Yes/No failed");
        }
        if (strcmp(buf, N == 2 ? "No" : "Yes")) {
            quitf(0, "wrong answer, Yes/No");
        }
        if (N == 2) {
            continue;
        }
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N + 1; j ++) {
                int c = 0;
                if (fscanf(fout, "%d", &c) != 1) {
                    quitf(0, "read color[i][j] failed");
                }
                if (c < 0 || c > N || ++ cnt[c] > c * 2) {
                    quitf(0, "color[i][j] out of range");
                }
                ++ deg[c][i], ++ deg[c][j + N];
            }
        }

        for (int c = 1; c <= N; c ++) {
            int d1 = 0, dm = 1;
            if (cnt[c] != c * 2) {
                quitf(0, "wrong answer, cnt[color[i][j]]");
            }
            cnt[c] = 0;
            for (int j = 1; j <= N * 2 + 1; j ++) {
                if (deg[c][j] == 1) d1 ++;
                if (deg[c][j] > 2) dm = 0;
                deg[c][j] = 0;
            }
            if (!d1 || !dm) {
                quitf(0, "wrong answer, not path");
            }
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}