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

int N, K;
int g[1 << 11 | 5][15], q[15];

void check(int a[], int b[]) {
    int qh = q[0] = 0, qt = 1, vis = 1;
    while (qh != qt) {
        int x = q[qh ++], y;
        int t = (a[x] ^ b[x]) & ~vis;
        for (vis |= t; t; t ^= 1 << y) {
            q[qt ++] = y = __builtin_ctz(t);;
        }
    }
    if (qt != N) {
        quitf(0, "wrong answer, check two graph");
    }
}
int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &N);
    if (fscanf(fout, "%d", &K) != 1 || K != (1 << N - 1)) {
        quitf(0, "wrong answer, line 1");
    }
    for (int k = 0; k < K; k ++) {
        for (int i = 0; i < N; i ++) {
            if (fscanf(fout, "%s", buf) != 1 || strlen(buf) != N) {
                quitf(0, "invalid output, read matrix [1]");
            }
            for (int j = 0; j < N; j ++) {
                if (buf[j] < '0' || buf[j] > '1')  {
                    quitf(0, "invalid output, read matrix [2]");
                }
                if (buf[j] == '1') g[k][i] |= 1 << j;
            }
        }
        for (int i = 0; i < N; i ++) {
            if (g[k][i] >> i & 1) {
                quitf(0, "invalid output, read matrix [3]");
            }
            for (int j = 0; j < i; j ++) {
                int x = g[k][i] >> j & 1;
                int y = g[k][j] >> i & 1;
                if (x != y) {
                    quitf(0, "invalid output, read matrix [4]");
                }
            }
        }
        for (int i = 0; i < k; i ++) {
            check(g[k], g[i]);
        }
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}