#include <stdio.h>
#include <stdlib.h>

#define MAX_N 3005

int N, M, R, Color;
int a[MAX_N][MAX_N];
int color[MAX_N], vis[MAX_N];
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N << 1];
int fath[MAX_N];
char buf[1 << 10];

void judge_exit(int score, const char* s) {
    printf("%d\n", score);
    fprintf(stderr, "%s\n", s);
    exit(0);
}

void read_input() {
    FILE* f = fopen("INPUT.TXT", "r");
    fscanf(f, "%d", &N);
    fscanf(f, "%d", &N);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            fscanf(f, "%d", &a[i][j]);
        }
    }
    fclose(f);
}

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
    Color += !vis[color[u]] ++;
    if (Color != a[R][u]) {
        sprintf(buf, "颜色错误，从%d到%d有%d种，期望有%d种", R, u, Color, a[R][u]);
        judge_exit(0, buf);
    }
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fa) {
            dfs(v, u);
        }
    }
    Color -= !-- vis[color[u]];
}

void read_user_output() {
    FILE* f = fopen("OUTPUT.TXT", "r");
    for (int i = 1; i <= N; i ++) {
        if (fscanf(f, "%d", &color[i]) != 1) {
            judge_exit(0, "输入数据不足_1");
        }
        if (color[i] < 1 || color[i] > N) {
            sprintf(buf, "颜色超出范围，color[%d]=%d", i, color[i]);
            judge_exit(0, buf);
        }
    }
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
    }
    for (int i = 1, j = 1; i < N; i ++) {
        int x, y;
        if (fscanf(f, "%d%d", &x, &y) != 2) {
            judge_exit(0, "输入数据不足_2");
        }
        if (x < 1 || x > N || y < 1 || y > N) {
            judge_exit(0, "节点编号超出范围");
        }
        int fx = get_fath(x);
        int fy = get_fath(y);
        if (fx == fy) {
            judge_exit(0, "不构成一棵树");
        } else {
            fath[fx] = fy;
            add_edge(x, y);
        }
    }
    for (R = 1; R <= N; R ++) {
        dfs(R, 0);
    }
    judge_exit(1, "答案正确");
}

int main() {
    // freopen("spj.out", "a", stdout);
    read_input();
    read_user_output();
    return 0;
}