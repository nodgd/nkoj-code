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

const int MAX_N = 1000000 + 5;

int N, M, K;
int a[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d%d%d", &N, &M, &K);
    K = K ? (7 * M + 7) / 8 : (M + 1) / 2;
    for (int i = 1; i <= N; i ++) {
        if (fscanf(fout, "%d", &a[i]) != 1 || 
            a[i] < 0 || a[i] > 1) {
            quitf(0, "read ans[i] failed, expect in [0,1]");
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }

    int cnt = 0;
    for (int i = 1; i <= M; i ++) {
        int u, v, w, x, y, z, t;
        fscanf(fin, "%d%d%d%d%d%d", &u, &v, &w, &x, &y, &z);
        t = (a[u] == x) || (a[v] == y) || (a[w] == z);
        cnt += t;
    }
    if (cnt < K) {
        sprintf(buf, "M=%d, cnt=%d, expect %d", M, cnt, K);
        quitf(0, buf);
    }
    quitf(1, "ok");
    return 0;
}