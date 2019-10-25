#include <stdio.h>

int main() {
    #define C *(s=s==t?t=rr+fread(rr,1,99999,stdin),rr:s)++
    #define I(v) {for(;c<48;c=C);for(v=0;47<c;c=C)v=v*10+c-48;}
    static char rr[99999],*s=rr,*t=rr,c;

    const int MAX_N = 300000 + 5;
    static int N, M, LOG;
    static int ey[MAX_N << 1], ez[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
    static int depth[MAX_N], dis[MAX_N], f[MAX_N][18];
    static int stack[MAX_N], stack_e[MAX_N], s_top = 0;
    static int pu[MAX_N], pv[MAX_N], plca[MAX_N], LONG, EDGE;
    static int x[MAX_N];
    I(N);
    I(M);
    for (int i = 1, j = 1; i < N; i ++) {
        int x, y, z;
        I(x);
        I(y);
        I(z);
        EDGE = EDGE < z ? z : EDGE;
        ey[j] = y;
        ez[j] = z;
        enext[j] = elast[x];
        elast[x] = j ++;
        ey[j] = x;
        ez[j] = z;
        enext[j] = elast[y];
        elast[y] = j ++;
    }
    stack[s_top] = 1;
    stack_e[s_top ++] = elast[1];
    while (s_top > 0) {
        int u = stack[-- s_top];
        int j = stack_e[s_top];
        if (depth[u] == 0) {
            depth[u] = depth[f[u][0]] + 1;
            for (int k = 1; ; k ++) {
                f[u][k] = f[f[u][k - 1]][k - 1];
                if (!f[u][k]) {
                    LOG = LOG < k - 1 ? k - 1 : LOG;
                    break;
                }
            }
        }
        for (; j; j = enext[j]) {
            int v = ey[j];
            if (v != f[u][0]) {
                f[v][0] = u;
                dis[v] = dis[u] + ez[j];
                stack[s_top] = u;
                stack_e[s_top ++] = enext[j];
                stack[s_top] = v;
                stack_e[s_top ++] = elast[v];
                break;
            }
        }
    }
    for (int i = 1; i <= M; i ++) {
        int u, v;
        I(u);
        I(v);
        pu[i] = u;
        pv[i] = v;
        if (depth[u] < depth[v]) {
            u ^= v, v ^= u, u ^= v;
        }
        for (int k = LOG; k >= 0; k --) {
            if (depth[f[u][k]] >= depth[v]) {
                u = f[u][k];
            }
        }
        for (int k = LOG; k >= 0; k --) {
            if (f[u][k] != f[v][k]) {
                u = f[u][k];
                v = f[v][k];
            }
        }
        if (u != v) {
            u = f[u][0];
        }
        plca[i] = u;
        int len = dis[pu[i]] + dis[pv[i]] - dis[u] * 2;
        LONG = LONG < len ? len : LONG;
    }
    int l = LONG - EDGE, r = LONG;
    l = l < 0 ? 0 : l;
    while (l < r) {
        int L = l + r >> 1;
        bool ok = false;
        for (int i = 1; i <= N; i ++) {
            x[i] = 0;
        }
        int P = 0;
        for (int i = 1; i <= M; i ++) {
            int len = dis[pu[i]] + dis[pv[i]] - dis[plca[i]] * 2;
            if (len > L) {
                P ++;
                x[pu[i]] ++;
                x[pv[i]] ++;
                x[plca[i]] -= 2;
            }
        }
        s_top = 0;
        stack[s_top] = 1;
        stack_e[s_top ++] = elast[1];
        while (s_top > 0) {
            int u = stack[-- s_top];
            int j = stack_e[s_top];
            for (; j; j = enext[j]) {
                int v = ey[j];
                if (v != f[u][0]) {
                    stack[s_top] = u;
                    stack_e[s_top ++] = enext[j];
                    stack[s_top] = v;
                    stack_e[s_top ++] = elast[v];
                    break;
                }
            }
            if (j == 0) {
                x[f[u][0]] += x[u];
            }
        }
        for (int i = 2; i <= N; i ++) {
            int e = dis[i] - dis[f[i][0]];
            if (x[i] == P && e >= LONG - L) {
                ok = true;
            }
        }
        if (ok) {
            r = L;
        } else {
            l = L + 1;
        }
    }
    printf("%d\n", l);
    return 0;
}