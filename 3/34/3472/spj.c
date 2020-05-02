#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_N 100005
#define MAX_M 400005

int N, M, d[MAX_N];
char c[MAX_N];
int ey[MAX_M], ez[MAX_M], enext[MAX_M], elast[MAX_N];
int nei[MAX_N], dis[MAX_N], n, h[MAX_N], hp[MAX_N];

void judge_exit(int score) {
    printf("%d\n", score);
    exit(0);
}

void heap_shift_up(int i) {
    int j = i >> 1, t = h[i];
    while (j >= 1) {
        if (dis[h[j]] > dis[t]) {
            h[i] = h[j];
            hp[h[i]] = i;
            i = j;
            j = i >> 1;
        } else {
            break;
        }
    }
    h[i] = t;
    hp[t] = i;
}

void heap_shift_down(int i) {
    int j = i << 1, t = h[i];
    while (j <= n) {
        if (j < n && dis[h[j]] > dis[h[j + 1]]) {
            j ++;
        }
        if (dis[t] > dis[h[j]]) {
            h[i] = h[j];
            hp[h[i]] = i;
            i = j;
            j = i << 1;
        } else {
            break;
        }
    }
    h[i] = t;
    hp[t] = i;
}

int main() {
    FILE* fi = fopen("INPUT.TXT", "r");
    fscanf(fi, "%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        fscanf(fi, "%d", &d[i]);
    }
    for (int i = 1, j = 2; i <= M; i ++) {
        int x, y;
        fscanf(fi, "%d%d", &x, &y);
        ey[j] = y;
        enext[j] = elast[x];
        elast[x] = j ++;
        ey[j] = x;
        enext[j] = elast[y];
        elast[y] = j ++;
        if (nei[x] == 0 || d[y] < d[nei[x]]) {
            nei[x] = y;
        }
        if (nei[y] == 0 || d[x] < d[nei[y]]) {
            nei[y] = x;
        }
    }
    fclose(fi);

    int ok = 1;
    for (int i = 1; i <= N; i ++) {
        if (d[i] < d[nei[i]]) {
            ok = 0;
            break;
        }
    }

    FILE* fo = fopen("OUTPUT.TXT", "r");
    if (!ok) {
        int ans = 0;
        if (fscanf(fo, "%d", &ans) != 1 || ans != -1) {
            judge_exit(0);
        }
        judge_exit(1);
        return 0;
    }
    if (fscanf(fo, "%s", c + 1) != 1 || strlen(c + 1) != N) {
        judge_exit(0);
    }
    int cw = 0;
    for (int i = 1; i <= N; i ++) {
        if (c[i] != 'W' && c[i] != 'B') {
            judge_exit(0);
        }
        cw += c[i] == 'W';
    }
    if (cw == 0 || cw == N) {
        judge_exit(0);
    }
    for (int i = 1; i <= M; i ++) {
        if (fscanf(fo, "%d", &ez[i << 1]) != 1 || ez[i << 1] < 1 || ez[i << 1] > 1000000000) {
            judge_exit(0);
        }
        ez[i << 1 | 1] = ez[i << 1];
    }
    fclose(fo);

    for (int i = 1; i <= N; i ++) {
        dis[i] = 1e9 + 1e3;
    }
    for (int i = 1; i <= M; i ++) {
        int x = ey[i << 1];
        int y = ey[i << 1 | 1];
        if (c[x] != c[y]) {
            dis[x] = dis[x] > ez[i << 1] ? ez[i << 1] : dis[x];
            dis[y] = dis[y] > ez[i << 1] ? ez[i << 1] : dis[y];
        }
    }
    for (int i = 1; i <= N; i ++) {
        if (dis[i] <= 1e9) {
            h[++ n] = i;
            hp[i] = i;
            heap_shift_up(n);
        }
    }
    while (n) {
        int u = h[1];
        h[1] = h[n --];
        hp[h[1]] = 1;
        hp[u] = 0;
        heap_shift_down(1);
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (c[u] == c[v] && dis[v] > dis[u] + ez[j]) {
                dis[v] = dis[u] + ez[j];
                if (!hp[v]) {
                    h[++ n] = v;
                    hp[v] = n;
                }
                heap_shift_up(hp[v]);
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        if (dis[i] != d[i]) {
            judge_exit(0);
        }
    }
    judge_exit(1);
    return 0;
}