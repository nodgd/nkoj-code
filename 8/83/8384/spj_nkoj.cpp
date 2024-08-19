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

const int MAX_N = 100000 + 5;

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }
    
    if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "YES")) {
        quitf(0, "wrong answer, line 1");
    }
    
    int L = 1e9, N, x[6], p[3];
    if (fscanf(fout, "%d%d%d", &p[0], &p[1], &p[2]) != 3 ||
        p[0] < -L || p[0] > L || p[1] < -L || p[1] > L || p[2] < -L || p[2] > L) {
        quitf(0, "invalid output, line 2");
    }

    fscanf(fin, "%d", &N);
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%d%d%d%d%d%d", &x[0], &x[1], &x[2], &x[3], &x[4], &x[5]);
        if ((p[0] < x[0] || p[0] > x[1]) &&
            (p[1] < x[2] || p[1] > x[3]) &&
            (p[2] < x[4] || p[2] > x[5])) {
            quitf(0, "wrong answer");
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}