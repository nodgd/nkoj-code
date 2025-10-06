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

const int MAX_N = 200000 + 5;
const int MAX_M = 500000 + 5;

int Id, T, N, M;
int a[MAX_N], b[MAX_N], d[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d%d", &Id, &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d%d", &N, &M);
        for (int i = 1; i <= N; i ++) {
            if (fscanf(fout, "%d", &a[i]) != 1 || a[i] < 1 || a[i] > N || d[a[i]]) {
                sprintf(buf, "case %d: invalid a[i]", tid);
                quitf(0, buf);
            }
            d[a[i]] = 1;
        }
        for (int i = 1; i <= N; i ++) {
            if (fscanf(fout, "%d", &b[i]) != 1 || b[i] < 1 || b[i] > N || !d[b[i]]) {
                sprintf(buf, "case %d: invalid b[i]", tid);
                quitf(0, buf);
            }
            d[b[i]] = 0;
        }
        for (int i = 1, u, v; i <= M; i ++) {
            fscanf(fin, "%d%d", &u, &v);
            d[u] ++, d[v] ++;
            if (1ll * (a[u] - a[v]) * (b[u] - b[v]) < 0) {
                sprintf(buf, "case %d: wrong answer (a[u]-a[v])*(b[u]-b[v])<0", tid);
                quitf(0, buf);
            }
        }
        int ans = 0, Ans = 0;
        for (int i = 1; i <= N; i ++) {
            ans += a[i] != b[i];
            Ans += d[i] < N - 1;
            d[i] = 0;
        }
        if (ans != Ans) {
            sprintf(buf, "case %d: wrong answer, user_ans=%d best_ans=%d", tid, ans, Ans);
            quitf(0, buf);
        }
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}