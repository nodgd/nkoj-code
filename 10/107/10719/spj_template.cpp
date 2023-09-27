int Ans = 0x0;

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <ctime>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char *rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 500000 + 5;

int N, K;
int a[MAX_N], b[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d%d", &N, &K);
    for (int i = 0; i < K; i ++) {
        if (fscanf(fout, "%d", &b[i]) != 1 || 
            b[i] <= 0 || b[i] >= (1 << 30)) {
            quitf(0, "invalid output, read failed");
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    for (int i = 0; i < N; i ++) {
        fscanf(fin, "%d", &a[i]);
    }

    sort(a, a + N);
    sort(b, b + K);
    for (int i = 0; i < K; i ++) {
        if (i && b[i] == b[i - 1]) {
            quitf(0, "invalid output, not unique");
        }
    }
    register int res = 0;
    for (int i = 0; i < K; i ++) {
        register int j = 0, bi = b[i], N8 = N & ~7;
        for (; j < N8; j += 8) {
            res += (a[j + 0] | bi) == bi;
            res += (a[j + 1] | bi) == bi;
            res += (a[j + 2] | bi) == bi;
            res += (a[j + 3] | bi) == bi;
            res += (a[j + 4] | bi) == bi;
            res += (a[j + 5] | bi) == bi;
            res += (a[j + 6] | bi) == bi;
            res += (a[j + 7] | bi) == bi;
        }
        for (; j < N; j ++) {
            res += (a[j] | bi) == bi;
        }
    }
    if (res != Ans) {
        quitf(0, "wrong answer");
    }
    quitf(1, "ok");
    return 0;
}