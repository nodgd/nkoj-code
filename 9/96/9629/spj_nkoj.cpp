#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 1000 + 5;
const int MAX_M = 2000 + 5;

int N, M, A, B;
int val[MAX_N];
int OP, K, ver[MAX_N], vis[MAX_N];
char e[MAX_N][MAX_N];
int q[MAX_N], qh, qt;

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        judge_exit(0, "file error");
    }

    fscanf(fin, "%d%d%d%d", &N, &M, &A, &B);
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%d", &val[i]);
    }
    for (int i = 1, x, y; i <= M; i ++) {
        fscanf(fin, "%d%d", &x, &y);
        e[x][y] = e[y][x] = 1;
    }
    fclose(fin);

    if (fscanf(fout, "%d", &OP) != 1 || OP < 0 || OP > 10000) {
        judge_exit(0, "OP error");
    }
    for (int o = 1; o <= OP; o ++) {
        if (fscanf(fout, "%d", &K) != 1 || K < 1 || K > N) {
            judge_exit(0, "K error");
        }
        for (int i = 1; i <= K; i ++) {
            if (fscanf(fout, "%d", &ver[i]) != 1 || ver[i] < 1 || ver[i] > N || vis[ver[i]] == o) {
                judge_exit(0, "x error");
            }
            vis[ver[i]] = o;
        }
        if (ver[1] != A) {
            judge_exit(0, "start error");
        }
        int tmp = val[ver[1]];
        for (int i = 2; i <= K; i ++) {
            if (!e[ver[i - 1]][ver[i]]) {
                judge_exit(0, "path error");
            }
            val[ver[i - 1]] = val[ver[i]];
        }
        val[ver[K]] = tmp;
    }
    
    if (val[A] != 1 || val[B] != N) {
        judge_exit(0, "wrong answer 1");
    }
    for (int i = 1; i <= N; i ++) {
        vis[i] = 0;
        e[i][i] = 0;
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            if (e[i][j]) {
                if (val[i] < val[j]) {
                    vis[j] ++;
                } else {
                    e[i][j] = 0;
                }
            }
        }
    }
    if (vis[A]) {
        judge_exit(0, "wrong answer 2");
    }
    q[qh = 0] = A, qt = 1;
    while (qh != qt) {
        int u = q[qh ++];
        for (int v = 1; v <= N; v ++) {
            if (e[u][v] && !-- vis[v]) {
                q[qt ++] = v;
            }
        }
    }
    if (qt != N) {
        judge_exit(0, "wrong answer 3");
    }
    judge_exit(1, "ok");
    return 0;
}