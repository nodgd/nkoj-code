#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(0x106d);
int pid;
char fn[1000];

const int MAX_N = 200000 + 5;

void gen_one(int N, string Ty = "") {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    
    static int p[MAX_N], pp[MAX_N], a[MAX_N], w[MAX_N];
    static pair<int,int> e[MAX_N];
    int A = 1e9;
    int W = 1e9;
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % A + 1;
    }
    for (int i = 2; i <= N; i ++) {
        int j = i >> 1;
        if (Ty == "+-+") {
            j = i - 1 - Rand() % 5;
            j = max(j, 1);
            // if (i > N * 0.7) {
            //     j = Rand() % 5 + 1;
            //     if (Rand() & 1) j = N * 0.7 + 1 - j;
            // }
        } else {
            if (i > N * 0.25) j = i - 1;
            if (i > N * 0.50) j = Rand() % 5 + 1;
            if (i > N * 0.75) j = Rand() % (i - 1) + 1;
        }
        e[i - 1] = make_pair(i, j);
        w[i - 1] = Rand() % W + 1;
    }

    // 我还真的跑个直径出来搞一个大凸包呢！
    if (Ty == "+-+") {
        static int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
        static int fath[MAX_N], dis[MAX_N], siz[MAX_N], son[MAX_N], rt;
        for (int i = 1; i <= N; i ++) elast[i] = 0;
        for (int i = 1, j = 1; i < N; i ++) {
            int x = e[i].first, y = e[i].second;
            ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
            ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
        }
        function<void(int,int)> dfs = [&] (int u, int fa) {
            int ms = 0;
            siz[u] = 1;
            for (int j = elast[u], v; j; j = enext[j]) {
                if ((v = ey[j]) != fa) {
                    dfs(v, u);
                    siz[u] += siz[v];
                    ms = max(ms, siz[v]);
                }
            }
            ms = max(ms, N - siz[u]);
            if (ms << 1 <= N) rt = u;
        };
        rt = 0;
        dfs(1, 0);

        function<void(int,int)> dfs2 = [&] (int u, int fa) {
            siz[u] = 1, son[u] = 0, dis[u] = dis[fa] + 1 + Rand() % 3;
            for (int j = elast[u], v; j; j = enext[j]) {
                if ((v = ey[j]) != fa) {
                    dfs2(v, u);
                    siz[u] += siz[v];
                    son[u] = siz[son[u]] < siz[v] ? v : son[u];
                }
            }
        };
        int amin = 1e9, amax = -1e9;
        long long tmin = 1e18, tmax = -1e18;
        function<void(int,int)> dfs3 = [&] (int u, int fa) {
            a[u] = dis[u] * 10 + Rand() % 5;
            a[u] = A - 1e6 - a[u];
            amin = min(amin, a[u]);
            amax = max(amax, a[u]);
            assert(A - 2e6 <= a[u] && a[u] <= A);
            for (int j = elast[u], v; j; j = enext[j]) {
                if ((v = ey[j]) != fa && v != son[u]) {
                    dfs3(v, u);
                }
            }
            if (son[u]) dfs3(son[u], u);
            for (int j = elast[u], v; j; j = enext[j]) {
                if ((v = ey[j]) != fa) {
                    long long t = 0.5 * (A - a[v]) * (A - a[v]) - 0.5 * (A - a[u]) * (A - a[u]);
                    tmax = max(tmax, t);
                    tmin = min(tmin, t);
                    w[j >> 1] = t;
                }
            }
        };
        dfs2(rt, 0);
        dfs3(rt, 0);
        printf("    rt=%d    amin=%d,amax=%lld    tmin=%lld,tmax=%lld\n", rt, amin, amax, tmin, tmax);
    }

    for (int i = 1; i <= N; i ++) p[i] = i;
    // shuffle(e + 1, e + N, Rand);
    shuffle(p + 1, p + 1 + N, Rand);
    for (int i = 1; i <= N; i ++) pp[p[i]] = i;
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        if (Ty == "a=1") a[pp[i]] = 1;
        fprintf(f, "%d%c", a[pp[i]], i < N ? ' ' : '\n');
    }
    for (int i = 1; i < N; i ++) pp[i] = i;
    shuffle(pp + 1, pp + N, Rand);
    for (int i = 1; i < N; i ++) {
        int j = pp[i];
        int x = e[j].first, y = e[j].second;
        if (Rand() & 1) swap(x, y);
        fprintf(f, "%d %d %d\n", p[x], p[y], w[j]);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(2000);
    gen_one(2000);
    gen_one(2e5, "a=1");
    gen_one(2e5, "a=1");
    gen_one(5e4);
    gen_one(5e4);
    gen_one(5e4, "+-+");
    gen_one(2e5);
    gen_one(2e5);
    gen_one(2e5, "+-+");
}