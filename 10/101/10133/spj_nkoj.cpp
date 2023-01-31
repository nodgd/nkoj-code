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

const int MAX_N = 500000 + 5;

int N, K, a[MAX_N];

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
    
    if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "TAK")) {
        quitf(0, "wrong answer TAK");
    }
    int la = 0, now;
    for (int i = 1, l = 1, r; i <= K; i ++, l = r + 1) {
        if (i == K) {
            r = N;
        } else if (fscanf(fout, "%d", &r) != 1 || r < l || r >= N) {
            quitf(0, "wrong answer v[i]");
        }
        now = 1.1e9;
        for (int j = l; j <= r; j ++) {
            if (la < a[j] && now > a[j]) {
                now = a[j];
            }
        }
        la = now;
    }
    if (la <= 1e9) {
        quitf(0, "wrong answer");
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}