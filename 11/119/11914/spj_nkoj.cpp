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

const int MAX_N = 15000 + 5;

int T, N, Mlim, M;
int a[MAX_N], n, b[MAX_N];
char s[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d%d", &N, &Mlim);
        for (int i = 0; i < N; i ++) {
            fscanf(fin, "%d", &a[i]);
        }
        if (fscanf(fout, "%d", &M) != 1) {
            quitf(0, "read m failed");
        }
        if (M < 1 || M > Mlim) {
            quitf(0, "invalid output: M not in [0,Mlim]");
        }
        for (int i = 0, t; i < M; i ++) {
            if (fscanf(fout, "%d", &t) != 1) {
                quitf(0, "read t failed");
            }
            if (t < 0 || t > 1) {
                quitf(0, "invalid output: t not in [0,1]");
            }
            if (fscanf(fout, "%s", s) != 1) {
                quitf(0, "read s failed");
            }
            if (strlen(s) != N) {
                quitf(0, "invalid output: strlen(s)!=n");
            }
            for (int i = 0; i < N; i ++) {
                if (s[i] < '0' || s[i] > '1') {
                    quitf(0, "invalid output: s[i] not in ['0','1']");
                }
            }
            n = 0;
            for (int i = 0; i < N; i ++) {
                if (s[i] == '1' && (a[i] & 1) == t) {
                    b[n ++] = a[i];
                }
            }
            for (int i = 0; i < N; i ++) {
                if (s[i] == '1' && (a[i] & 1) == (t ^ 1)) {
                    b[n ++] = a[i];
                }
            }
            for (int i = N - 1; i >= 0; i --) {
                if (s[i] == '1') {
                    a[i] = b[-- n];
                }
            }
        }
        for (int i = 0; i < N; i ++) {
            if (a[i] != i) {
                quitf(0, "wrong answer, sort failed");
            }
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}