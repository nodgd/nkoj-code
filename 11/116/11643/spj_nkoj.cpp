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

const int MAX_N = 1000 + 5;

int T, N, K, a[MAX_N], v[MAX_N];
char f[MAX_N][MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d%d", &N, &K);
        int Kmax = N * (N - 1) / 2 - (N - 1) / 2;
        if (N <= 3 || K <= Kmax) {
            if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "YES")) {
                quitf(0, "wrong answer, expect YES");
            }
            for (int i = 1; i <= N; i ++) {
                if (fscanf(fout, "%d", &a[i]) != 1 || 
                    a[i] < 1 || a[i] > N || v[a[i]] == tid) {
                    quitf(0, "wrong answer, not permutation");
                }
                v[a[i]] = tid;
            }
            for (int i = N; i >= 1; i --) {
                for (int j = i + 1; j <= N; j ++) {
                    f[i][j] = a[i] > a[j];
                    f[i][j] ^= f[i][j - 1];
                    f[i][j] ^= f[i + 1][j];
                    f[i][j] ^= f[i + 1][j - 1];
                    K -= f[i][j];
                }
            }
            if (K != 0) {
                quitf(0, "wrong answer, odd subarray != K");
            }
        } else {
            if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "NO")) {
                quitf(0, "wrong answer, expect NO");
            }
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}