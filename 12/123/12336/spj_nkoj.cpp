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

const int MAX_N = 100 + 5;

int T, N, M, K;
int p[MAX_N], q[MAX_N], f[MAX_N];

int solve() {
    int ok = 1;
    if (M == N) {
        for (int i = 1; i <= N && ok; i ++) {
            ok &= p[i] == q[i];
        }
        return ok;
    } else if (M == N - 1) {
        for (int i = 1; i <= N; i ++) {
            if (p[1] != q[i]) continue;
            for (int j = 1, k = i; j <= N; j ++) {
                ok &= p[j] == q[k++], k -= k > N ? N : 0;
            }
        }
        return ok;
    } else if (~M & 1) {
        for (int i = 1; i <= N; i ++) f[i] = 0;
        for (int i = 1; i <= N; i ++) {
            for (int j = p[i]; j <= N; j += j & -j) ok ^= f[j];
            for (int j = p[i]; j >= 1; j -= j & -j) f[j] ^= 1;
        }
        for (int i = N; i >= 1; i --) {
            for (int j = q[i]; j >= 1; j -= j & -j) f[j] ^= 1;
            for (int j = q[i]; j <= N; j += j & -j) ok ^= f[j];
        }
        return ok;
    } else {
        return 1;
    }
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }
    double sco = 1;

    fscanf(fin, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d%d", &N, &M);
        for (int i = 1; i <= N; i ++) {
            fscanf(fin, "%d", &p[i]);
        }
        for (int i = 1; i <= N; i ++) {
            fscanf(fin, "%d", &q[i]);
        }
        if (solve()) {
            if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "YES")) {
                quitf(0, "wrong answer, expect YES");
            }
            if (fscanf(fout, "%d", &K) != 1 || K > N * N * N * 2 || K < 0) {
                quitf(0, "invalid output, read K");
            }
            if (K > N * N * N) sco = 0.2;
            for (int k = 1; k <= K; k ++) {
                int a, b;
                if (fscanf(fout, "%d%d", &a, &b) != 2 || 
                    a < 1 || a > N - M + 1 || b < 1 || b > N - M + 1) {
                    quitf(0, "invalid output, read a,b");
                }
                if (a < b) {
                    for (int i = a; i < b; i ++) f[i] = p[i + M];
                    for (int i = b; i < b + M; i ++) f[i] = p[i - b + a];
                    for (int i = a; i < b + M; i ++) p[i] = f[i];
                } else if (a > b) {
                    for (int i = b; i < b + M; i ++) f[i] = p[i - b + a];
                    for (int i = b + M; i < a + M; i ++) f[i] = p[i - M];
                    for (int i = b; i < a + M; i ++) p[i] = f[i];
                }
            }
            for (int i = 1; i <= N; i ++) {
                if (p[i] != q[i]) {
                    quitf(0, "wrong answer, p[i]!=q[i]");
                }
            }
        } else {
            if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "NO")) {
                quitf(0, "wrong answer, expect NO");
            }
        }
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }
    quitf(sco, "ok");
    return 0;
}