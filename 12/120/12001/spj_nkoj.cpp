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

const int MAX_N = 1000 + 5;

int N;
int a[MAX_N], b[MAX_N], p[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &N);
    for (int i = 1; i <= N; i ++) {
        if (fscanf(fout, "%d", &b[i]) != 1 || 
            b[i] < 0 || b[i] >= N || p[b[i]]) {
            quitf(0, "invalid output, read b[i]");
        }
        p[b[i]] = i;
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }

    for (int i = 0; i < N; i ++) {
        int l = p[i] > 1 ? b[p[i] - 1] : -1;
        int r = p[i] < N ? b[p[i] + 1] : -1;
        for (int j = 0; j < i; j ++) {
            fscanf(fin, "%d", &a[j]);
            if (j > i - 1 >> 1 && (a[j] == l || a[j] == r)) {
                quitf(0, "wrong answer, bad permutation");
            }
        }
    }
    quitf(1, "ok");
    return 0;
}