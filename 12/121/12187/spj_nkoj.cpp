#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 100 + 5;

int T, N;
int a[MAX_N], b[MAX_N], c[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d", &N);
        int sum = 0;
        for (int i = 0; i < N; i ++) {
            fscanf(fin, "%d", &a[i]);
            sum += a[i];
        }
        if (sum % N) {
            if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "NO")) {
                quitf(0, "wrong answer, expect NO");
            }
        } else {
            if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "YES")) {
                quitf(0, "wrong answer, expect YES");
            }
            for (int i = 0; i < N; i ++) {
                if (fscanf(fout, "%d", &b[i]) != 1 || b[i] < 1 || b[i] > N) {
                    quitf(0, "invalid output, read int failed");
                }
                c[a[i]] ++;
                c[b[i]] --;
            }
            for (int i = 0; i <= N; i ++) {
                if (c[i]) {
                    quitf(0, "wrong answer, not shuffle");
                }
            }
            for (int i = 0, j; i < N; c[j] = 1, i ++) {
                if (c[j = (i + b[i]) % N]) {
                    quitf(0, "wrong answer, bad scheme");
                }
            }
            for (int i = 0; i < N; i ++) {
                c[i] = 0;
            }
        }
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}