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

const int MAX_N = 100000 + 5;

int N, M, Q;
int fath[MAX_N], trs[MAX_N], trb[MAX_N], h[MAX_N];
int siz[MAX_N], dep[MAX_N], son[MAX_N], anc[MAX_N];
int qr[MAX_N], qa[MAX_N], qb[MAX_N], qx[MAX_N];

void dfs1(int u) {
    siz[u] = 1, dep[u] = dep[fath[u]] + 1;
    for (int v = trs[u]; v; v = trb[v]) {
        dfs1(v);
        siz[u] += siz[v];
        son[u] = siz[son[u]] < siz[v] ? v : son[u];
    }
}
void dfs2(int u, int anc_) {
    anc[u] = anc_;
    if (son[u]) dfs2(son[u], anc_);
    for (int v = trs[u]; v; v = trb[v]) {
        if (v != son[u]) dfs2(v, v);
    }
}
int get_lca(int u, int v) {
    while (anc[u] != anc[v]) {
        if (dep[anc[u]] > dep[anc[v]]) {
            u = fath[anc[u]];
        } else {
            v = fath[anc[v]];
        }
    }
    return dep[u] < dep[v] ? u : v;
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "Yes")) {
        quitf(0, "wrong answer, expect 'Yes'");
    }
    fscanf(fin, "%d", &N);
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%d", &fath[i]);
        trb[i] = trs[fath[i]], trs[fath[i]] = i;
    }
    fscanf(fin, "%d%d", &M, &Q);
    for (int i = 0; i < M; i ++) {
        if (fscanf(fout, "%d", &h[i]) != 1 || h[i] < 0 || h[i] > N) {
            quitf(0, "invalid output, line 2");
        }
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }
    dfs1(0);
    dfs2(0, 0);
    for (int i = 1; i <= Q; i ++) {
        fscanf(fin, "%d", &qr[i]);
    }
    for (int i = 1; i <= Q; i ++) {
        fscanf(fin, "%d", &qa[i]);
    }
    for (int i = 1; i <= Q; i ++) {
        fscanf(fin, "%d", &qb[i]);
    }
    for (int i = 1; i <= Q; i ++) {
        fscanf(fin, "%d", &qx[i]);
    }
    for (int i = 1; i <= Q; i ++) {
        int a = h[qa[i]], b = h[qb[i]], c = qr[i];
        int x = get_lca(a, b) ^ get_lca(a, c) ^ get_lca(b, c);
        if (x != qx[i]) {
            quitf(0, "wrong answer, bad scheme");
        }
    }
    quitf(1, "ok");
    return 0;
}