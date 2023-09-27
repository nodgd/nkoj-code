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

int N, M, K;
int a[MAX_N][MAX_N], a_[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "fill error");
    }

    fscanf(fin, "%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            fscanf(fin, "%d", &a[i][j]);
        }
    }
    fclose(fin);

    if (fscanf(fout, "%d", &K) != 1 || K < 0 || K > 1e5) {
        quitf(0, "invalid K");
    }
    for (int i = 1; i <= K; i ++) {
        int op = 0, x = 0, y = 0;
        if (fscanf(fout, "%d%d%d", &op, &x, &y) != 3 ||
            op < 1 || op > 2 ||
            x < 1 || x > (op == 1 ? N : M) ||
            y < 0 || y >= (op == 1 ? M : N)) {
            quitf(0, "invalid operation");
        }
        if (op == 1) {
            for (int j = 1; j <= M; j ++) {
                a_[(j + y - 1) % M + 1] = a[x][j];
            }
            for (int j = 1; j <= M; j ++) {
                a[x][j] = a_[j];
            }
        } else {
            for (int j = 1; j <= N; j ++) {
                a_[(j + y - 1) % N + 1] = a[j][x];
            }
            for (int j = 1; j <= N; j ++) {
                a[j][x] = a_[j];
            }
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    for (int i = 1, x = 0; i <= N; i ++) {
        for (int j = 1; j <= M; j ++, x ++) {
            if (a[i][j] != x) {
                quitf(0, "wrong answer, final");
            }
        }
    }
    quitf(1, "ok");
    return 0;
}