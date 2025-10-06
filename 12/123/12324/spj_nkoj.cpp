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

const int MAX_N = 3000 + 5;
typedef long long i64;

int N, K;
i64 a[MAX_N], b[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }
    
    fscanf(fin, "%d", &N);
    for (int i = 0; i < N; i ++) {
        a[i] = i;
        fscanf(fin, "%lld", &b[i]);
    }

    if (fscanf(fout, "%d", &K) != 1 || K < 0 || K > N * 2) {
        quitf(0, "invalid output, read k");
    }
    for (int k = 1; k <= K; k ++) {
        i64 t, x;
        if (fscanf(fout, "%lld%lld", &t, &x) != 2 ||
            t < 1 || t > 2 || x < 1 || x > 1e14) {
            quitf(0, "invalid output, read t,k");
        }
        if (t == 1) {
            for (int i = 0; i < N; i ++) {
                a[i] += x;
            }
        } else {
            for (int i = 0; i < N; i ++) {
                a[i] %= x;
            }
        }
    }
    for (int i = 0; i < N; i ++) {
        if (a[i] != b[i]) {
            quitf(0, "wrong answer, a[i]!=b[i]");
        }
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}