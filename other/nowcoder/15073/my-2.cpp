#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, M;
struct Require {
    int op, l, r, x;
} b[MAX_N];
int ans[MAX_N];
int E, elast[MAX_N], dis[MAX_N];
struct Edge {
    int y, z, next;
} e[MAX_N * 3];

void add_edge(int x, int y, int z) {
    E ++, e[E].y = y, e[E].z = z, e[E].next = elast[x], elast[x] = E;
}
void spfa() {
    static int s[MAX_N], st, ins[MAX_N];
    st = 0;
    for (int i = N; i >= 0; i --) {
        dis[i] = i, s[st ++] = i, ins[i] = 1;
    }
    while (st) {
        int u = s[-- st];
        ins[u] = 0;
        for (int j = elast[u], v; j; j = e[j].next) {
            if (dis[v = e[j].y] > dis[u] + e[j].z) {
                dis[v] = dis[u] + e[j].z;
                if (!ins[v]) ins[v] = 1, s[st ++] = v;
            }
        }
    }
}
int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= M; i ++) {
        scanf("%d%d%d%d", &b[i].op, &b[i].l, &b[i].r, &b[i].x);
        b[i].l --;
    }
    for (int k = 0; k < 20; k ++) {
        for (int i = 1; i <= M; i ++) {
            int op = b[i].op, x = b[i].x >> k & 1;
            if (op == 1 && x == 0) {
                add_edge(b[i].l, b[i].r, 0);
            } else if (op == 1 && x == 1) {
                add_edge(b[i].r, b[i].l, -1);
            } else if (op == 2 && x == 0) {
                add_edge(b[i].l, b[i].r, b[i].r - b[i].l - 1);
            } else {
                add_edge(b[i].r, b[i].l, b[i].l - b[i].r);
            }
        }
        for (int i = 1; i <= N; i ++) {
            add_edge(i - 1, i, 1);
            add_edge(i, i - 1, 0);
        }
        spfa();
        for (int i = 1; i <= N; i ++) {
            ans[i] |= (dis[i] - dis[i - 1]) << k;
        }
        for (int i = 0; i <= N; i ++) elast[i] = 0;
        E = 0;
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", ans[i], i < N ? ' ' : '\n');
    }
    return 0;
}