#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[32 << 20];
void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

typedef long long i64;
const int MAX_N = 500000 + 5;

int N, C, R, M;
i64 F;
int a[MAX_N], b[MAX_N];


int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        judge_exit(0, "file error");
    }

    fscanf(fin, "%d%d%d%lld", &N, &C, &R, &F);
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%d", &a[i]);
    }

    if (fscanf(fout, "%d", &M) != 1 || M < 0 || M > N) {
        judge_exit(0, "invalid length");
    }
    for (int i = 1; i <= M; i ++) {
        if (fscanf(fout, "%d", &b[i]) != 1 || b[i] < -1e9 || b[i] > 1e9) {
            judge_exit(0, "invalid value");
        }
        if (i > 1 && 1ll * b[i] * b[i - 1] >= 0) {
            judge_exit(0, "not wave");
        }
    }

    if (1ll * R * (N - M) > F) {
        judge_exit(0, "wrong answer (>f)");
    }
    i64 D = (F - 1ll * R * (N - M)) / C;
    int k = 1;
    for (int i = 1; i <= N && k <= M; i ++) {
        k += abs(a[i] - b[k]) <= D;
    }
    if (k <= M) {
        judge_exit(0, "wrong answer");
    }
    if (fscanf(fout, "%s", buf) != -1) {
        judge_exit(0, "extra output");
    }
    judge_exit(1, "ok");
    return 0;
}