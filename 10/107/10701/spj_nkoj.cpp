#include <cstdio>
#include <cstdlib>
#include <cstring>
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
const int MAX_N = 500 + 5;
const int MAX_M = 500 * 500 + 5;

int T, N, M;
int a[MAX_N], b[MAX_N];
i64 f[MAX_N][MAX_N], fr[MAX_N], fc[MAX_N];
i64 nv[2], v[2][MAX_M], vc[2][MAX_M];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d", &N);
        i64 X = 0;
        for (int i = 1; i <= N; i ++) {
            fscanf(fin, "%d", &a[i]);
            X += a[i];
        }
        for (int i = 1; i <= N; i ++) {
            fscanf(fin, "%d", &b[i]);
            X += b[i];
        }
        X = N * N - (X % (N * 2 - 1) != 0);

        for (int i = 1; i <= N; i ++) {
            fr[i] = fc[i] = 0;
        }
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                if (fscanf(fout, "%lld", &f[i][j]) != 1 || 
                    f[i][j] < -1e18 || f[i][j] > 1e18) {
                    quitf(0, "invalid output");
                }
                fr[i] += f[i][j];
                fc[j] += f[i][j];
            }
        }
        for (int i = 1, k = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++, k ++) {
                v[0][k] = a[i] + b[j];
                v[1][k] = fr[i] + fc[j] - f[i][j];
            }
        }
        auto zip = [] (int p) {
            i64 &n = nv[p] = 0, *v = ::v[p], *vc = ::vc[p];
            sort(v + 1, v + 1 + N * N);
            for (int i = 1; i <= N * N; i ++) {
                if (i == 1 || v[i] != v[n]) {
                    v[++ n] = v[i], vc[n] = 1;
                } else {
                    vc[n] ++;
                }
            }
        };
        zip(0), zip(1);

        int ans = 0;
        for (int i = 1, j = 1; i <= nv[1]; i ++) {
            for (; j <= nv[0] && v[0][j] < v[1][i]; j ++);
            if (j <= nv[0] && v[0][j] == v[1][i]) {
                int x = vc[0][j], y = vc[1][i];
                ans += x < y ? x : y;
            }
        }
        if (ans != X) {
            quitf(0, "wrong answer");
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}