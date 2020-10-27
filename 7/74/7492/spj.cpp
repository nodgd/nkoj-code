#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

using namespace std;

typedef long long i64;

const int MAX_N = 100000 + 5;

int N;
i64 f0[MAX_N], f[MAX_N];
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
pair<i64,int> a[MAX_N];
int fath[MAX_N], siz[MAX_N], ans;
FILE *fs, *fr;

void solve() {
    for (int i = 1; i <= N; i ++) {
        a[i].first = f0[i];
        a[i].second = i;
    }
    sort(a + 1, a + 1 + N);
    i64 f1 = 0;
    for (int i = N; i > 1; i --) {
        int u = a[i].second;
        f1 += ++ siz[u];
        i64 f_fa = f0[u] + siz[u] * 2 - N;
        int j = lower_bound(a + 1, a + 1 + N, make_pair(f_fa, 0)) - a;
        int v = a[j].second;
        if (j >= i || a[j].first != f_fa) {
            ans = -1;
            return;
        }
        fath[u] = v;
        siz[v] += siz[u];
    }
    if (f1 != a[1].first) {
        ans = -1;
        return;
    }
}

void dfs1(int u, int fa) {
    fath[u] = fa;
    siz[u] = 1;
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fa) {
            if (siz[v]) {
                fprintf(fs, "0\n");
                fprintf(fr, "用户输出的不是树\n");
                exit(0);
            }
            dfs1(v, u);
            siz[u] += siz[v];
        }
    }
    if (u != 1) {
        f[1] += siz[u];
    }
}
void dfs2(int u, int fa) {
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fa) {
            f[v] = f[u] + N - siz[v] * 2;
            dfs2(v, u);
        }
    }
}

int main(int argc, char* argv[]) {
    FILE *fi = fopen(argv[1], "r");
    fscanf(fi, "%d", &N);
    for (int i = 1; i <= N; i ++) {
        fscanf(fi, "%lld", &f0[i]);
    }
    fclose(fi);
    solve();

    int full_score = atoi(argv[4]);
    FILE *fo = fopen(argv[2], "r");
    fs = fopen(argv[5], "w");
    fr = fopen(argv[6], "w");
    if (ans == -1) {
        if (fscanf(fo, "%d", &ans) != 1 || ans != -1) {
            fprintf(fs, "0\n");
            fprintf(fr, "期望答案 %d 但用户答案 %d\n", -1, ans);
            return 0;
        }
    } else {
        for (int i = 1, j = 1; i < N; i ++) {
            int x = 0, y = 0;
            if (fscanf(fo, "%d%d", &x, &y) != 2 || x < 1 || x > N || y < 1 || y > N || x == y) {
                fprintf(fo, "0\n");
                fprintf(fr, "第 %d 行格式错误\n", i);
                return 0;
            }
            ey[j] = y;
            enext[j] = elast[x];
            elast[x] = j ++;
            ey[j] = x;
            enext[j] = elast[y];
            elast[y] = j ++;
        }
    }
    static char buf[1 << 20];
    if (fscanf(fo, "%s", buf) != -1 && strlen(buf) > 0) {
        fprintf(fs, "0\n");
        fprintf(fr, "用户输出了多余的内容\n");
        return 0;
    }
    if (ans != -1) {
        memset(siz, 0, sizeof(siz));
        dfs1(1, 0);
        for (int i = 1; i <= N; i ++) {
            if (!siz[i]) {
                fprintf(fs, "0\n");
                fprintf(fr, "用户输出的不是树\n");
                return 0;
            }
        }
        dfs2(1, 0);
        for (int i = 1; i <= N; i ++) {
            if (f[i] != f0[i]) {
                fprintf(fs, "0\n");
                fprintf(fr, "方案不正确，期望 f[%d]=%lld 但用户方案 f[%d]=%lld\n", i, f0[i], i, f[i]);
                return 0;
            }
        }
    }
    fprintf(fs, "%d\n", full_score);
    fprintf(fr, "正确\n");
    return 0;
}