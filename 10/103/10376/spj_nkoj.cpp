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

const int MAX_N = 10000 + 5;

int N, M, Q;
int v[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");

    fscanf(fin, "%d%d%d", &N, &M, &Q);
    for (int i = 1; i <= N; i ++) {
        if (fscanf(fout, "%d", &v[i]) != 1) {
            quitf(0, "invalid output");
        }
        if (v[i] < 0 || v[i] > M) {
            sprintf(buf, "v[%d]=%d, expect in range [%d,%d]", i, v[i], 0, M);
            quitf(0, buf);
        }
    }
    for (int i = 1; i <= Q; i ++) {
        int a, b, t, l, r;
        fscanf(fin, "%d%d%d%d", &a, &b, &l, &r);
        t = v[a] + v[b];
        if (t < l || t > r) {
            sprintf(buf, "v[%d]+v[%d]=%d, expect in range [%d,%d]", a, b, t, l, r);
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}