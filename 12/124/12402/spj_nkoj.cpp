long long Ans = 0x0;
#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(double sco, const char* rep) {
    printf("%.2lf\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 200000 + 5;

int N;
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
long long ew[MAX_N], ec[MAX_N], dis[MAX_N], leaf_dis, leaf_cnt;
void dfs(int u, int fa) {
    int son_cnt = 0;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dis[v] = dis[u] + ew[j >> 1];
            son_cnt ++;
            dfs(v, u);
        }
    }
    if (son_cnt) return;
    if (leaf_cnt ++ == 0) {
        leaf_dis = dis[u];
    } else if (leaf_dis != dis[u]) {
        quitf(0.5, "wrong answer, leaf_dis are not all equal");
    }
}
int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &N);
    for (int i = 1, j = 2, x, y; i < N; i ++) {
        fscanf(fin, "%d%d%lld%lld", &x, &y, &ew[i], &ec[i]);
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    long long ans = 0, w;
    if (fscanf(fout, "%lld", &ans) != 1) {
        quitf(0, "invalid output, read ans");
    }
    if (ans != Ans) {
        quitf(0, "wrong answer, line 1");
    }
    ans = 0;
    for (int i = 1; i < N; i ++) {
        if (fscanf(fout, "%lld", &w) != 1) {
            quitf(0, "invalid output, read new_w[i]");
        }
        ans += (w > ew[i] ? w - ew[i] : ew[i] - w) * ec[i];
        if (ans > Ans) break;
        ew[i] = w;
    }
    if (ans != Ans) {
        quitf(0.5, "wrong answer, sum(abs(new_w[i]-w[i])*c[i])!=ans");
    }
    dfs(1, 0);
    quitf(1, "ok");
    return 0;
}