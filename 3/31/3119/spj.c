#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef double f64;

#define MAX_N 200005

int get_max(int a, int b) {
    return a > b ? a : b;
}
f64 get_abs(f64 a) {
    return a > 0 ? a : -a;
}
void judge_exit(int score) {
    printf("%d\n", score);
    exit(0);
}

int N;
int w[MAX_N], elast[MAX_N];
int vis[MAX_N], siz[MAX_N], gc, ans_city;
struct Edge {
    int y, z, next;
} e[MAX_N << 1];
f64 ans, now_ans, now_dans, dans[MAX_N];
int user_city = -1;
f64 user_cost = -1;

void dfs_find_gc(int u, int fa, int n) {
    int ms = 0;
    siz[u] = 1;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (!vis[v] && v != fa) {
            dfs_find_gc(v, u, n);
            siz[u] += siz[v];
            ms = get_max(ms, siz[v]);
        }
    }
    ms = get_max(ms, n - siz[u]);
    gc = ms << 1 <= n ? u : gc;
}
void dfs_collect(int u, int fa, int dis) {
    f64 tmp = sqrt(dis);
    now_ans += w[u] * tmp * dis;
    now_dans += w[u] * tmp;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
            dfs_collect(v, u, dis + e[j].z);
        }
    }
}
void solve_conq(int u, int n) {
    dfs_find_gc(u, 0, n);
    vis[u = gc] = 1;
    now_ans = 0;
    f64 sum_dans = 0;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        now_dans = 0;
        dfs_collect(v, u, e[j].z);
        dans[v] = now_dans;
        sum_dans += now_dans;
    }
    if (ans > now_ans) {
        ans = now_ans;
        ans_city = u;
    }
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (!vis[v] && sum_dans - 2 * dans[v] < 0) {
            solve_conq(v, siz[v] < siz[u] ? siz[v] : n - siz[u]);
        }
    }
}

int main() {
    FILE* fi = fopen("INPUT.TXT", "r");
    FILE* fo = fopen("OUTPUT.TXT", "r");
    fscanf(fi, "%d", &N);
    if (fscanf(fo, "%d%lf", &user_city, &user_cost) != 2 ||
        user_city < 1 || user_city > N) {
        judge_exit(0);
    }
    fclose(fo);

    for (int i = 1; i <= N; i ++) {
        fscanf(fi, "%d", &w[i]);
    }
    for (int i = 1, j = 1; i < N; i ++) {
        int x, y, z;
        fscanf(fi, "%d%d%d", &x, &y, &z);
        e[j].y = y;
        e[j].z = z;
        e[j].next = elast[x];
        elast[x] = j ++;
        e[j].y = x;
        e[j].z = z;
        e[j].next = elast[y];
        elast[y] = j ++;
    }
    fclose(fi); 
    ans = 1e100;
    solve_conq(1, N);
    
    if (get_abs(user_cost - ans) > 1e-6 &&
        get_abs(user_cost - ans) > 1e-6 * ans) {
        judge_exit(0);
    }
    now_ans = 0;
    dfs_collect(user_city, 0, 0);
    if (get_abs(now_ans - ans) > 1e-6 &&
        get_abs(now_ans - ans) > 1e-6 * ans) {
        judge_exit(0);
    }
    judge_exit(1);
    return 0;
}