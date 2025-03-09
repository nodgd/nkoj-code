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

const int MAX_N = 500000 + 5;

int N, a[MAX_N], b[MAX_N];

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
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%d", &b[i]);
    }
    int min_a = 2e9, min_b = 2e9;
    long long diff_a = 0, diff_b = 0;
    for (int i = 1, g; i <= N; i ++) {
        if (fscanf(fout, "%d", &g) != 1 || g < 0 || g > 1) {
            quitf(0, "invalid output");
        }
        if (g == 0) {
            diff_a += a[i];
            diff_b -= b[i];
            min_b = min_b > b[i] ? b[i] : min_b;
        } else {
            diff_a -= a[i];
            diff_b += b[i];
            min_a = min_a > a[i] ? a[i] : min_a;
        }
    }
    if (diff_a + min_a < 0) {
        quitf(0, "alice is jealous of bob");
    }
    if (diff_b + min_b < 0) {
        quitf(0, "bob is jealous of alice");
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}
