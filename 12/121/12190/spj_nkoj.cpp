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

const int MAX_N = 1000 + 5;
typedef long long i64;

int N, M;
i64 row[MAX_N], col[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            i64 a;
            if (fscanf(fout, "%lld", &a) != 1 || 
                a < INT_MIN || a > INT_MAX) {
                quitf(0, "invalid output");
            }
            row[i] += a;
            col[j] += a;
        }
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            i64 t = col[j] - row[i], c;
            t = t >= 0 ? t : -t;
            fscanf(fin, "%lld", &c);
            if (t != c) {
                quitf(0, "wrong answer");
            }
        }
    }
    quitf(1, "ok");
    return 0;
}