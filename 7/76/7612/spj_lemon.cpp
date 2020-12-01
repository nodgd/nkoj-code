#include <cstdio>
#include <cstdlib>

using namespace std;

const int MAX_N = 20 + 5;
const int MAX_M = 60 + 5;
const int MAX_L = 1000000 + 5;

int L, N, M, ok;
int ey[MAX_M], ez[MAX_M], enext[MAX_M], elast[MAX_N];
char go[MAX_N], vis[MAX_L];

FILE *fin, *fout, *fans, *fsco, *frep;
int full_score;

void judge_exit(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    exit(0);
}

void dfs_init(int u) {
    if (u == N) {
        go[u] = 1;
        return;
    }
    go[u] = 2;
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (!go[v]) dfs_init(v);
        if (go[v] == 1) go[u] = 1;
    }
}


void dfs(int u, int d) {
    if (u == N) {
        if (d < 0 || d >= L || vis[d]) {
            fprintf(frep, "d=%d, vis=%d\n", d, (int) vis[d]);
            judge_exit(0, "graph error 1");
        }
        vis[d] = 1, ok ++;
        return;
    }
    for (int j = elast[u]; j; j = enext[j]) {
        if (go[ey[j]] == 1) {
            dfs(ey[j], d + ez[j]);
        }
    }
}

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    fscanf(fin, "%d", &L);
    if (fscanf(fout, "%d %d\n", &N, &M) != 2 || N < 2 || N > 20 || M < 1 || M > 60) {
        judge_exit(0, "n,m error");
    }
    for (int i = 1; i <= M; i ++) {
        int x, y, z;
        if (fscanf(fout, "%d %d %d\n", &x, &y, &z) != 3 || x < 1 || x > N || y < 1 || y > N || x >= y || z < 0 || z > 1e6) {
            judge_exit(0, "edge error");
        }
        ey[i] = y, ez[i] = z, enext[i] = elast[x], elast[x] = i;
    }
    if (1) {
        static char buf[1000];
        if (fscanf(fout, "%s", buf) != -1) {
            judge_exit(0, "extra output error\n");
        }
    }
    dfs_init(1, 0);
    dfs(1, 0);
    if (ok != L) {
        judge_exit(0, "graph error 2");
    }
    judge_exit(full_score, "ok");
    return 0;
}