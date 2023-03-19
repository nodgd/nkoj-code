#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

using namespace std;

typedef long long i64;
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}
FILE *fin, *fout;
char buf[1 << 20];

const int MAX_N = 200 + 5;
const int MAX_K = 40000 + 5;

int T, N, M, n;
i64 a[MAX_N][MAX_N], b[MAX_K];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d%d", &N, &M);
        if (fscanf(fout, "%d",  &n) != 1 || n != N * M) {
            quitf(0, "read cnt failed");
        }
        n = 0;
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= M; j ++) {
                if (fscanf(fout, "%s", buf) != 1) {
                    quitf(0, "read a[i][j] failed");
                }
                int len = strlen(buf);
                if (len > 19) {
                    quitf(0, "read a[i][j] failed");
                }
                __int128_t t = 0;
                for (int i = 0; i < len; i ++) {
                    if (buf[i] < '0' || buf[i] > '9') {
                        quitf(0, "read a[i][j] failed");
                    }
                    t = t * 10 + (buf[i] - '0');
                }
                if (t > LONG_LONG_MAX) {
                    quitf(0, "read a[i][j] failed");
                }
                a[i][j] = t;
                b[n ++] = a[i][j];
            }
        }
        for (int i = 1; i + 3 <= N; i ++) {
            for (int j = 1; j + 3 <= M; j ++) {
                i64 x = a[i + 0][j + 0] ^ a[i + 0][j + 1] ^ a[i + 1][j + 0] ^ a[i + 1][j + 1];
                i64 y = a[i + 0][j + 2] ^ a[i + 0][j + 3] ^ a[i + 1][j + 2] ^ a[i + 1][j + 3];
                i64 u = a[i + 2][j + 0] ^ a[i + 2][j + 1] ^ a[i + 3][j + 0] ^ a[i + 3][j + 1];
                i64 v = a[i + 2][j + 2] ^ a[i + 2][j + 3] ^ a[i + 3][j + 2] ^ a[i + 3][j + 3];
                if (x != v || y != u) {
                    quitf(0, "wrong answer");
                }
            }
        }
        sort(b, b + n);
        for (int i = 1; i < n; i ++) {
            if (b[i] == b[i - 1]) {
                quitf(0, "wrong answer");
            }
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}