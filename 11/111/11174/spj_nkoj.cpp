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


int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    int N, D;
    long long sum = 0;
    fscanf(fin, "%d%d", &N, &D);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            int a, b;
            fscanf(fin, "%d", &a);
            if (fscanf(fout, "%d", &b) != 1) {
                quitf(0, "read b[i][j] failed");
            }
            sum += a < b ? b - a : a - b;
            if (sum * 2 > D * N * N) {
                quitf(0, "wrong answer: cost");
            }
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}