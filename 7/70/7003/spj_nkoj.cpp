#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

using namespace std;

char buf[1 << 20];
void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    exit(0);
}

int main() {
    FILE *fin = fopen("input.txt", "r");
    FILE *fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        judge_exit(0, "file error");
    }

    int N, K;
    fscanf(fin, "%d%d", &N, &K);
    vector<int> L(N), R(N), D(N), U(N);
    for (int i = 0; i < N; ++i) {
        fscanf(fin, "%d%d%d%d", &L[i], &D[i], &R[i], &U[i]);
    }

    vector<int> x(K), y(K);
    for (int i = 0; i < K; ++i) {
        if (fscanf(fout, "%d%d", &x[i], &y[i]) != 2) {
            judge_exit(0, "invalid output");
        }
    }
    for (int i = 0; i < N; ++i) {
        bool fl = false;
        for (int j = 0; j < K; ++j)
            if (L[i] <= x[j] && x[j] <= R[i] && D[i] <= y[j] && y[j] <= U[i]) {
                fl = true;
                break;
            }
        if (!fl) {
            // quitf(_wa, "steak L=%d, D=%d, R=%d, U=%d not sticked by any skewer", L[i], D[i], R[i], U[i]);
            judge_exit(0, "wrong answer");
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        judge_exit(0, "extra output");
    }
    //quitf(_ok, "all steak sticked");
    judge_exit(1, "ok");

    return 0;
}
