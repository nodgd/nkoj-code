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

typedef long long i64;
const int MAX_N = 1000000 + 5;

int N;
i64 a[MAX_N], b[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "YES")) {
        quitf(0, "wrong answer, expect YES");
    }
    fscanf(fin, "%d%lld", &N, &b[1]);
    for (int i = 1; i <= N; i ++) {
        if (fscanf(fout, "%lld", &a[i]) != 1 ||
            a[i] < 0 || a[i] > 1e18) {
            quitf(0, "read a[i] failed");
        }
    }
    if (fscanf(fout, "%s", &buf) != -1) {
        quitf(0, "extra output");
    }
    for (int i = 1; i <= N - 2; i ++) {
        fscanf(fin, "%lld", &b[i]);
        i64 x = a[i] < a[i + 1] ? a[i] : a[i + 1];
        x = x < a[i + 2] ? x : a[i + 2];
        i64 y = a[i] > a[i + 1] ? a[i] : a[i + 1];
        y = y > a[i + 2] ? y : a[i + 2];
        if (b[i] != y - x) {
            quitf(0, "wrong answer, b[i]!=max-min");
        }
    }
    quitf(1, "ok");
    return 0;
}