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

const int MAX_N = 100000 + 5;

int T, N, M1, M2;
int al[MAX_N], ar[MAX_N], af[MAX_N], ai[MAX_N];

bool cmp(int i, int j) {
    return ar[i] < ar[j] || ar[i] == ar[j] && al[i] > al[j];
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d", &N);
        for (int i = 1; i <= N; i ++) {
            fscanf(fin, "%d%d", &al[i], &ar[i]);
            af[i] = 0;
        }
        for (int i = 1, j; i <= N >> 1; i ++) {
            if (fscanf(fout, "%d", &j) != 1 || 
                j < 1 || j > N || af[j]) {
                quitf(0, "invalid output, read j");
            }
            af[j] = 1, ai[i] = j;
        }
        sort(ai + 1, ai + 1 + N / 2, cmp);
        M1 = 0;
        for (int i = 1, r = 0; i <= N >> 1; i ++) {
            if (r < al[ai[i]]) {
                M1 ++, r = ar[ai[i]];
            }
        }
        for (int i = 1; i <= N; i ++) ai[i] = i;
        sort(ai + 1, ai + 1 + N, cmp);
        M2 = 0;
        for (int i = 1, r = 0; i <= N; i ++) {
            if (r < al[ai[i]]) {
                M2 ++, r = ar[ai[i]];
            }
        }
        if (M2 != M1 << 1) {
            sprintf(buf, "wrong answer, case%d M1=%d, M2=%d\n", tid, M1, M2);
            quitf(0, buf);
        }
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}