#include <cstdio>
#include <cstdlib>
#include <string>
#include <algorithm>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

typedef long long i64;
const int MAX_N = 1000 + 5;
const int MAX_N2 = 1000 * 1001 / 2 + 5;

int T, N, K;
i64 a[MAX_N], sa[MAX_N], b[MAX_N2];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d%d", &N, &K);
        sa[0] = 0;
        for (int i = 1; i <= N; i ++) {
            if (fscanf(fout, "%lld", &a[i]) != 1) {
                quitf(0, "invalid output, read a[i] failed");
            }
            if (a[i] < 0 || a[i] > 1e9) {
                quitf(0, "invalid output, a[i] out of range");
            }
            sa[i] = sa[i - 1] + a[i];
        }

        int n = 0;
        for (int l = 1; l <= N; l ++) {
            for (int r = l; r <= N; r ++) {
                b[n ++] = sa[r] - sa[l - 1];
            }
        }
        sort(b, b + n);
        n = unique(b, b + n) - b;
        if (n != K) {
            quitf(0, "wrong answer, ans != k");
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}