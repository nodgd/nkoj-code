#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

typedef long long i64;
const int MAX_N = 200000;

int N, M, Ty, K, C;
int v[MAX_N], vis[MAX_N];
i64 e[MAX_N];

bool check_edge(int x, int y) {
    if (x > y) swap(x, y);
    i64 t = (i64)x << 20 | y;
    int j = lower_bound(e + 1, e + 1 + M, t) - e;
    return e[j] == t;
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d%d", &N, &M);
    for (int i = 1, x, y; i <= M; i ++) {
        fscanf(fin, "%d%d", &x, &y);
        if (x > y) swap(x, y);
        e[i] = (i64)x << 20 | y;
    }
    sort(e + 1, e + 1 + M);
    for (K = 1; K * K < N; K ++);

    if (fscanf(fout, "%d", &Ty) != 1 || Ty < 1 || Ty > 2) {
        quitf(0, "Line 1 invalid");
    }
    if (Ty == 1) {
        for (int i = 1; i <= K; i ++) {
            if (fscanf(fout, "%d", &v[i]) != 1 || v[i] < 1 || v[i] > N || vis[v[i]]) {
                quitf(0, "Ty=1, Line 2 invalid");
            }
            vis[v[i]] = 1;
        }
        for (int i = 1; i <= K; i ++) {
            for (int j = i + 1; j <= K; j ++) {
                if (check_edge(v[i], v[j])) {
                    quitf(0, "Ty=1, wrong answer");
                }
            }
        }
    } else {
        if (fscanf(fout, "%d", &C) != 1 || C < K || C > N) {
            quitf(0, "Ty=2, Line 2 invalid");
        }
        for (int i = 1; i <= C; i ++) {
            if (fscanf(fout, "%d", &v[i]) != 1 || v[i] < 1 || v[i] > N || vis[v[i]]) {
                quitf(0, "Ty=2, Line 3 invalid");
            }
            vis[v[i]] = 1;
        }
        v[0] = v[C];
        for (int i = 1; i <= C; i ++) {
            if (!check_edge(v[i - 1], v[i])) {
                quitf(0, "Ty=2, wrong answer");
            }
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}