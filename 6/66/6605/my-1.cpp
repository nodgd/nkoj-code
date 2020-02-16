#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 3000 + 5;

int Ty, N, M;
int a[MAX_N][MAX_N];
int fath[MAX_N], color_fath[MAX_N];
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int s[MAX_N], n;

int get_fath(int u) {
    return fath[u] == u ? u : fath[u] = get_fath(fath[u]);
}

void add_edge(int x, int y) {
    ey[++ M] = y;
    enext[M] = elast[x];
    elast[x] = M;
    ey[++ M] = x;
    enext[M] = elast[y];
    elast[y] = M;
}

void dfs(int u, int fa) {
    // printf("u=%d,n=%d,s1=%d,s2=%d\n", u, n, s[1], s[2]);
    if (n >= 2 && 
        a[u][s[1]] == a[fa][s[1]] &&
        a[u][s[1]] == a[u][s[2]] &&
        a[u][s[1]] == a[fa][s[2]] + 1) {
        // printf("s1=%d,u=%d\n", s[1], u);
        int x = get_fath(s[1]);
        int y = get_fath(u);
        if (x != y) {
            fath[x] = y;
            return;
        }
    }
    if (color_fath[u] != color_fath[fa]) {
        s[++ n] = u;
    }
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fa) {
            dfs(v, u);
        }
    }
    if (s[n] == u) {
        s[n --] = 0;
    }
}

int main() {
    scanf("%d%d", &Ty, &N);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            scanf("%d", &a[i][j]);
        }
    }
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = i + 1; j <= N; j ++) {
            if (a[i][j] == 1) {
                int x = get_fath(i);
                int y = get_fath(j);
                if (x != y) {
                    fath[x] = y;
                    add_edge(i, j);
                }
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        fath[i] = get_fath(i);
        color_fath[i] = fath[i];
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = i + 1; j <= N; j ++) {
            if (a[i][j] == 2) {
                int x = get_fath(i);
                int y = get_fath(j);
                if (x != y) {
                    fath[x] = y;
                    add_edge(i, j);
                }
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        fath[i] = color_fath[i];
    }
    for (int i = 1; i <= N; i ++) {
        // printf("dfs root=%d\n", i);
        dfs(i, 0);
    }
    for (int i = 1; i <= N; i ++) {
        color_fath[i] = get_fath(i);
        printf("%d%c", color_fath[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i < M; i += 2) {
        printf("%d %d\n", ey[i], ey[i + 1]);
    }
    fprintf(stderr, "running_time=%d\n", clock());
    return 0;
}