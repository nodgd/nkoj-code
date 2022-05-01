#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}

const int MAX_N = 1000000 + 5;

int N;
struct Pad {
    int x, y, t, i, go[4];
    inline bool operator < (const Pad &p) const {
        return x < p.x || x == p.x && y < p.y;
    }
} pad[MAX_N];
int ans[MAX_N];
int X, Y, vx[MAX_N], vy[MAX_N], xlast, ylast[MAX_N];
int fath[MAX_N], deg[MAX_N];
int E, elast[MAX_N], ey[MAX_N], enext[MAX_N];
int vis[MAX_N], vis_;

void init_go() {
    sort(pad + 1, pad + 1 + N);
    for (int i = 1; i <= N; i ++) {
        vx[i] = pad[i].x;
        vy[i] = pad[i].y;
    }
    sort(vx + 1, vx + 1 + N);
    sort(vy + 1, vy + 1 + N);
    X = unique(vx + 1, vx + 1 + N) - vx - 1;
    Y = unique(vy + 1, vy + 1 + N) - vy - 1;
    for (int i = 1; i <= N; i ++) {
        pad[i].x = lower_bound(vx + 1, vx + 1 + X, pad[i].x) - vx;
        pad[i].y = lower_bound(vy + 1, vy + 1 + Y, pad[i].y) - vy;
    }
    for (int i = 1; i <= N; i ++) {
        if (pad[i].x != pad[i - 1].x) xlast = 0;
        int j = xlast;
        pad[i].go[3] = j;
        if (j) pad[j].go[1] = i;
        xlast = i;
        j = ylast[pad[i].y];
        pad[i].go[2] = j;
        if (j) pad[j].go[0] = i;
        ylast[pad[i].y] = i;
    }
}

int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}
void build_graph() {
    for (int i = 1; i <= N * 2 + 1; i ++) {
        fath[i] = i;
    }
    auto get_node = [] (int i, int d) {
        if (!i) return 1;
        return i << 1 | d - pad[i].t >> 1 & 1;
    };
    for (int i = 1; i <= N; i ++) {
        for (int d = 0; d < 4; d ++) {
            int x = get_node(i, d);
            int y = get_node(pad[i].go[d], d ^ 2);
            x = get_fath(x), y = get_fath(y);
            if (x > y) swap(x, y);
            fath[y] = x;
        }
    }
    for (int i = 1, j = 2; i <= N; i ++) {
        int x = get_fath(i << 1), y = get_fath(i << 1 | 1);
        if (x > y) swap(x, y);
        deg[x] ++, deg[y] ++;
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
}

void dfs_euler(int u, int &t) {
    for (int &jj = elast[u], j; j = jj; jj = enext[jj]) {
        if (!vis[j >> 1]) {
            vis[j >> 1] = -1;
            dfs_euler(ey[j], t);
            vis[j >> 1] = t;
            t ^= 1;
        }
    }
}
int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        pad[i].x = read_int();
        pad[i].y = read_int();
        pad[i].t = read_char() == '/';
        pad[i].i = i;
    }
    init_go();
    build_graph();
    for (int i = 2; i <= N * 2 + 1; i ++) {
        if (fath[i] == i && (deg[i] & 7)) {
            printf("-1\n");
            return 0;
        }
    }
    vis_ = 2, dfs_euler(1, vis_);
    for (int j = 2; j <= N * 2 + 1; j += 2) {
        if (vis[j >> 1] == 2) {
            vis[j >> 1] = 0;
            enext[j] = elast[ey[j ^ 1]];
            elast[ey[j ^ 1]] = j;
            enext[j ^ 1] = elast[ey[j]];
            elast[ey[j]] = j ^ 1;
        }
    }
    vis_ = 4;
    for (int i = 1; i <= N * 2 + 1; i ++) {
        dfs_euler(i, vis_);
    }
    for (int j = 2; j <= N * 2 + 1; j += 2) {
        if (vis[j >> 1] == 3) {
            vis[j >> 1] = 0;
            enext[j] = elast[ey[j ^ 1]];
            elast[ey[j ^ 1]] = j;
            enext[j ^ 1] = elast[ey[j]];
            elast[ey[j]] = j ^ 1;
        }
    }
    vis_ = 6;
    for (int i = 1; i <= N * 2 + 1; i ++) {
        dfs_euler(i, vis_);
    }
    for (int i = 1; i <= N; i ++) {
        ans[pad[i].i] = vis[i] - 3;
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", ans[i], i < N ? ' ' : '\n');
    }
    return 0;
}