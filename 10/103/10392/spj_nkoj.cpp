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

const int MAX_N = 50 + 5;

int N, a[MAX_N], M, b[MAX_N], c[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &N);
    int sum = 0;
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%d", &a[i]);
        sum += a[i];
    }
    if ((N & 1) && sum % N ||
        (~N & 1) && sum % (N >> 1)) {
        if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "No")) {
            quitf(0, "wrong answer, expect No");
        }
    } else {
        if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "Yes")) {
            quitf(0, "wrong answer, expect No");
        }
        if (fscanf(fout, "%d", &M) != 1 || M < 0 || M > 10000) {
            quitf(0, "Invalid output, line 2");
        }
        for (int i = 1; i <= M; i ++) {
            for (int j = 1; j <= N; j ++) {
                if (fscanf(fout, "%d", &b[j]) != 1 || b[j] < 1 || b[j] > N || c[b[j]] == i) {
                    quitf(0, "Invalid output, permutation");
                }
                c[b[j]] = i, a[j] += b[j];
            }
        }
        for (int i = 2; i <= N; i ++) {
            if (a[i] != a[1]) {
                quitf(0, "wrong answer, final");
            }
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}