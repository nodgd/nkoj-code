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

const int MAX_N = 200000 + 5;

int T, N, M, a[MAX_N], f[MAX_N];
char b[MAX_N];

int solve() {
    for (int k = 1; k <= N; k ++) {
        long long s = 0;
        for (int i = 1; i <= M; i ++) {
            if (a[i] > k) {
                s += a[i] - k;
            }
        }
        if (s <= 1ll * k * (N - k)) {
            return k;
        }
    }
    return -1;
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }
    
    fscanf(fin, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d%d", &N, &M);
        for (int i = 1; i <= M; i ++) {
            fscanf(fin, "%d", &a[i]);
        }
        int Ans = solve(), ans = 0;
        if (fscanf(fout, "%d", &ans) != 1 || ans != Ans) {
            quitf(0, "wrong answer, ans");
        }
        for (int i = 0; i < N; i ++) {
            if (fscanf(fout, "%s", buf) != 1 || strlen(buf) != M) {
                quitf(0, "invalid output, read failed");
            }
            for (int j = 0; j < M; j ++) {
                if (buf[j] != '.' && buf[j] != '#') {
                    quitf(0, "invalid output, '.' and '#'");
                }
                int k = i * M + j;
                f[k] = buf[j] == '#';
                if (i && f[k] < f[k - M]) {
                    f[k] = f[k - M];
                }
                if (j && f[k] < f[k - 1]) {
                    f[k] = f[k - 1];
                }
                if (i && j && buf[j] == '#' && f[k] < f[k - M - 1] + 1) {
                    f[k] = f[k - M - 1] + 1;
                }
            }
        }
        if (f[N * M - 1] != ans) {
            quitf(0, "wrong answer, after DP");
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}