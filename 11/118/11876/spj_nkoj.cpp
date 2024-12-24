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

int N, K, a[MAX_N];
int M;

bool solve() {
    return N > 2 || a[1] <= a[2] || a[2] + K <= a[1];
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d%d", &N, &K);
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%d", &a[i]);
    }
    if (!solve()) {
        if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "No")) {
            quitf(0, "wrong answer, expect 'No'");
        }
    } else {
        if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "Yes")) {
            quitf(0, "wrong answer, expect 'Yes'");
        }
        if (fscanf(fout, "%d", &M) != 1 || M < 0 || M > 500000) {
            quitf(0, "wrong answer, M out of range");
        }
        for (int j = 1, i, t; j <= M; j ++) {
            if (fscanf(fout, "%d", &i) != 1 || i < 1 || i >= N) {
                quitf(0, "wrong answer, i out of range");
            }
            t = a[i], a[i] = a[i + 1] + K, a[i + 1] = t;
        }
        for (int i = 2; i <= N; i ++) {
            if (a[i - 1] > a[i]) {
                quitf(0, "wrong answer, a[i-1]>a[i]");
            }
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}