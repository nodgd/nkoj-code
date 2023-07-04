double Ans = 0x0;

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <algorithm>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 200000 + 5;
const double EPS = 1e-6;

int N, M, A, B, x[MAX_N];
double ans, y[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d%d%d%d", &N, &M, &A, &B);
    for (int i = 1; i <= N; i ++) {
        if (fscanf(fout, "%lf", &y[i]) != 1) {
            quitf(0, "read y[i] failed");
        }
        if (y[i] < 1 || y[i] > M) {
            quitf(0, "y[i] value error");
        }
        if (i > 1 && (y[i] - y[i - 1] < A - EPS || y[i] - y[i - 1] > B + EPS)) {
            quitf(0, "y[i] - y[i - 1] error");
        }
    }
    if (fscanf(fout, "%lf", &ans) != 1) {
        quitf(0, "read ans failed");
    }
    if (abs(ans - Ans) / max(1.0, max(abs(ans), abs(Ans))) > EPS) {
        quitf(0, "wrong answer, line 2");
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }

    ans = 0;
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%d", &x[i]);
        ans += (y[i] - x[i]) * (y[i] - x[i]);
    }
    if (abs(ans - Ans) / max(1.0, max(abs(ans), abs(Ans))) > EPS) {
        quitf(0, "wrong answer, line 1");
    }
    quitf(1, "ok");
    return 0;
}