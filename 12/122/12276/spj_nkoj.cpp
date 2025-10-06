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

const int MAX_N = 200000 + 5;

int T, N;
int v[MAX_N], a[MAX_N * 2], pl[MAX_N], pr[MAX_N], f[MAX_N], w[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d", &N);
        int ans = 1;
        for (int i = 1; i <= N; i ++) {
            fscanf(fin, "%d", &v[i]);
            if (v[i] > i) ans = 0;
        }
        if (!ans) {
            if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "No")) {
                quitf(0, "wrong answer, expect 'No'");
            }
        } else {
            if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "Yes")) {
                quitf(0, "wrong answer, expect 'Yes'");
            }
            
            for (int i = 1; i <= N; i ++) {
                pl[i] = 0, pr[i] = 0, w[i] = i;
            }
            for (int i = 1; i <= N * 2; i ++) {
                if (fscanf(fout, "%d", &a[i]) != 1 || a[i] < 1 || a[i] > N) {
                    quitf(0, "invalid output, read a[i] failed");
                }
                if (i <= N && !pl[a[i]]) {
                    pl[a[i]] = i;
                } else if (i > N && !pr[a[i]]) {
                    pr[a[i]] = i;
                } else {
                    quitf(0, "wrong answer, bad permutation");
                }
            }

            for (int i = 1; i <= N; i ++) f[i] = 1e9;
            for (int i = N * 2; i > N; i --) {
                int x = a[i];
                for (int j = pl[a[i]]; j <= N; j += j & -j) {
                    f[j] = f[j] > x ? x : f[j];
                }
                for (int j = pl[a[i]]; j >= 1; j -= j & -j) {
                    w[x] = w[x] > f[j] ? f[j] : w[x];
                }
            }
            for (int i = 1; i <= N; i ++) f[i] = 1e9;
            for (int i = N + 1; i <= N * 2; i ++) {
                int x = a[i];
                for (int j = pl[a[i]]; j >= 1; j -= j & -j) {
                    f[j] = f[j] > x ? x : f[j];
                }
                for (int j = pl[a[i]]; j <= N; j += j & -j) {
                    w[x] = w[x] > f[j] ? f[j] : w[x];
                }
            }
            for (int i = 1; i <= N; i ++) {
                if (v[i] != w[i]) {
                    quitf(0, "wrong answer, mex!=v[i]");
                }
            }
        }
    }

    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}