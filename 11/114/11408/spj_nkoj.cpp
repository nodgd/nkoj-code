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

const int MAX_L = 100 + 5;
const int MAX_N = 100 + 5;

int T, N, K, L;
char s[MAX_L][MAX_N << 1];
int f[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }
    
    auto gcd = [] (int x, int y) -> int {
        for (int t; y; t = x, x = y, y = t % x);
        return x;
    };
    fscanf(fin, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d%d%d", &N, &K, &L);
        if (gcd(N, K) != 1) {
            if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "NO")) {
                sprintf(buf, "Case %d: wrong answer, expect NO", tid);
                quitf(0, buf);
            }
        } else {
            if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "YES")) {
                sprintf(buf, "Case %d: wrong answer, expect YES", tid);
                quitf(0, buf);
            }
            for (int i = 0; i < L; i ++) {
                if (fscanf(fout, "%s", buf) != 1 || strlen(buf) != N) {
                    sprintf(buf, "Case %d: invalid output, expect length==N", tid);
                    quitf(0, buf);
                }
                int k = 0;
                for (int j = 0; j < N; j ++) {
                    if (buf[j] < '0' || buf[j] > '1') {
                        sprintf(buf, "Case %d: invalid output, expect 01 string", tid);
                        quitf(0, buf);
                    }
                    k += buf[j] == '1';
                    s[i][j] = s[i][j + N] = buf[j];
                }
                if (k != K) {
                    sprintf(buf, "Case %d: invalid output, expect count('1')==K", tid);
                    quitf(0, buf);
                }
            }

            // check trans A
            char *a = s[0], *b;
            f[0] = -1;
            for (int i = 1, j = -1; i < N; i ++) {
                for (; j >= 0 && a[i] != a[j + 1]; j = f[j]);
                f[i] = j += a[i] == a[j + 1];
            }
            for (int k = 1, ok; k < L; k ++) {
                b = s[k], ok = 0;
                for (int i = 0, j = -1; i < N + N; i ++) {
                    for (; j >= 0 && b[i] != a[j + 1]; j = f[j]);
                    j += b[i] == a[j + 1];
                    if (j == N - 1) ok = 1;
                }
                if (!ok) {
                    sprintf(buf, "Case %d: wrong answer, S[%d]->S[%d] transform A failed", tid, 0, k);
                    quitf(0, buf);
                }
            }

            // check trans B
            for (int k = 1; k < L; k ++) {
                a = s[k - 1], b = s[k];
                int p[3] = {}, pc = 0, ok = 0;
                sprintf(buf, "Case %d: wrong answer, S[%d]->S[%d] transform B failed", tid, k - 1, k);
                for (int i = 0; i < N; i ++) {
                    if (a[i] == b[i]) continue;
                    if (pc == 2) quitf(0, buf);
                    p[pc ++] = i;
                }
                if (pc != 2) quitf(0, buf);
                if (p[0] + 1 == p[1] && a[p[0]] == '1' && a[p[1]] == '0') ok = 1;
                if (p[0] == 0 && p[1] == N - 1 && a[p[1]] == '1' && a[p[0]] == '0') ok = 1;
                if (!ok) quitf(0, buf);
            }
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}