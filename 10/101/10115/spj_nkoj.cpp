#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

typedef long long i64;
const int MAX_N = 200000 + 5;
const i64 LIM = 1e12;

int N, a[MAX_N];
i64 x[MAX_N], s;
char buf[1000];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }
    
    fscanf(fin, "%d", &N);
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%d", &a[i]);
    }
    fclose(fin);

    if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "Yes")) {
        quitf(0, "expect 'Yes' but ...");
    }
    for (int i = 1; i <= N; i ++) {
        if (fscanf(fout, "%lld", &x[i]) != 1) {
            quitf(0, "expect x[i] but ...");
        }
        if (x[i] < -LIM || x[i] > LIM) {
            quitf(0, "x[i] out of range");
        }
        if (i > 1 && x[i - 1] >= x[i]) {
            quitf(0, "x[i] not increasing");
        }
        s += a[i] * x[i];
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    if (s != 0) {
        quitf(0, "wrong answer");
    }
    quitf(1, "ok");
    return 0;
}