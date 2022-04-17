#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}
#ifndef ANS_
#define ANS_
int Ans = 5;
#endif

const int MAX_N = 400000 + 5;
const int MAX_E = 600000 + 5;

int A, B, M, ans;
int E, elast[MAX_N], ey[MAX_E], enext[MAX_E];
int dfn[MAX_N], low[MAX_N], dfn_, ins[MAX_N], s[MAX_N], top;

void add_edge(int x, int y) {
    ey[++ E] = y, enext[E] = elast[x], elast[x] = E;
}
void dfs_tarjan(int u) {
    dfn[u] = low[u] = ++ dfn_, ins[u] = 1, s[top ++] = u;
    for (int j = elast[u], v; j; j = enext[j]) {
        if (!dfn[v = ey[j]]) {
            dfs_tarjan(v);
            low[u] = low[u] > low[v] ? low[v] : low[u];
        } else if (ins[v]) {
            low[u] = low[u] > dfn[v] ? dfn[v] : low[u];
        }
    }
    if (dfn[u] == low[u]) {
        for (ans ++; s[top] != u; ins[s[-- top]] = 0);
    }
}
int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        judge_exit(0, "file error");
    }

    if (fscanf(fout, "%d", &ans) != 1) {
        judge_exit(0, "line 1: invalid output");
    } else if (ans != Ans) {
        judge_exit(0, "line 1: wrong answer");
    }

    fscanf(fin, "%d%d%d", &A, &B, &M);
    for (int i = 1; i < A; i ++) {
        add_edge(i, i + 1);
    }
    for (int i = 1; i < B; i ++) {
        add_edge(i + A, i + A + 1);
    }
    for (int i = 1; i <= M; i ++) {
        int x, y, d;
        fscanf(fin, "%d%d", &x, &y);
        if (fscanf(fout, "%d", &d) != 1 || d < 0 || d > 1) {
            sprintf(buf, "line %d number %d: invalid output", 2, i);
            judge_exit(0, buf);
        }
        if (d == 0) {
            add_edge(x, y + A);
        } else {
            add_edge(y + A, x);
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        judge_exit(0, "extra output");
    }

    ans = 0;
    for (int i = 1; i <= A + B; i ++) {
        if (!dfn[i]) {
            dfs_tarjan(i);
        }
    }
    if (ans != Ans) {
        judge_exit(0, "answer does not match the scheme");
    }
    judge_exit(1, "ok");
    return 0;
}