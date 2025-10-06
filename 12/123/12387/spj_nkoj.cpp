#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(double sco, const char* rep) {
    printf("%.15lf\n", sco);
    printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 1000 + 5;

int N, M, a[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &N);
    for (int i = 0; i < N; i ++) {
        fscanf(fin, "%d", &a[i]);
    }
    if (fscanf(fout, "%d", &M) != 1 || M < 0 || M > 1e5) {
        quitf(0, "invalid output, line 1");
    }
    double cost = 0;
    for (int k = 0; k < M; k ++) {
        if (fscanf(fout, "%s", buf) != 1 || strlen(buf) != N) {
            quitf(0, "invalid output, string [1]");
        }
        int c = 0, j = N;
        for (int i = N - 1; i >= 0; i --) {
            if (buf[i] < '0' || buf[i] > '1') {
                quitf(0, "invalid output, string [2]");
            }
            if (buf[i] == '1') {
                a[j] = a[i], j = i, c ++;
            }
        }
        a[j] = a[N];
        if (!c) {
            quitf(0, "invalid output, string [3]");
        }
        cost += 1.0 / c;
    }

    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }
    for (int i = 0; i < N; i ++) {
        if (a[i] != i + 1) {
            quitf(0, "wrong answer, final");
        }
    }
    double score = 
        cost <= 2 ? 1 :
        cost <= 3 ? 0.7 :
        cost <= 32 - __builtin_clz(N) ? 0.4 :
        cost <= N * 0.5 ? 0.1 :
        0;
    sprintf(buf, "ok, cost=%.6lf, sco=%.6lf", cost, score);
    quitf(score, buf);
    return 0;
}