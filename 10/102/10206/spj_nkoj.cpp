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

const int MAX_N = 2000 + 5;

int N, Q, fa[MAX_N], a[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }
    
    fscanf(fin, "%d", &N);
    for (int i = 1; i < N; i ++) {
        fscanf(fin, "%d", &fa[i]);
    }
    fa[0] = -1;
    for (int i = 0; i < N; i ++) {
        fscanf(fin, "%d", &a[i]);
    }

    if (fscanf(fout, "%d", &Q) != 1 || Q < 0 || Q > 25000) {
        quitf(0, "invalid output, line 1");
    }
    for (int i = 1, v; i <= Q; i ++) {
        if (fscanf(fout, "%d", &v) != 1 || v < 0 || v >= N) {
            quitf(0, "invalid output");
        }
        for (int x = a[0], y; v >= 0; v = fa[v]) {
            y = a[v], a[v] = x, x = y;
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    for (int i = 0; i < N; i ++) {
        if (a[i] != i) {
            quitf(0, "wrong anwer");
        }
    }
    quitf(1, "ok");
    return 0;
}