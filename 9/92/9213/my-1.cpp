#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 30000 + 5;
const int MAX_V = 60000 + 15;
const int MAX_E = 400000 + 5;
const int INF32 = 1e9;

int N, L;
struct Segment {
    int l, r, c;
} a[MAX_N];
int B, b[MAX_V], bc[MAX_V], bv[MAX_V];

int S, T, E, V;
int elast[MAX_V], fio[MAX_V];
int dis[MAX_V], gap[MAX_V], ecur[MAX_V];
struct Edge {
    int y, c, next;
} e[MAX_E];

void add_edge(int x, int y, int c) {
    e[E].y = y;
    e[E].c = c;
    e[E].next = elast[x];
    elast[x] = E ++;
    e[E].y = x;
    e[E].c = 0;
    e[E].next = elast[y];
    elast[y] = E ++;
}
void add_edge(int x, int y, int cd, int cu) {
    if (cu - cd) add_edge(x, y, cu - cd);
    fio[x] -= cd, fio[y] += cd;
}

void bfs() {
    static int q[MAX_V], qh, qt;
    for (int i = 1; i <= V; i ++) {
        dis[i] = V;
        ecur[i] = elast[i];
    }
    dis[T] = 0, q[qh = 0] = T, qt = 1;
    while (qh != qt) {
        int u = q[qh ++];
        for (int j = elast[u], v; j; j = e[j].next) {
            if (dis[v = e[j].y] > dis[u] + 1) {
                dis[v] = dis[u] + 1;
                q[qt ++] = v;
            }
        }
    }
    for (int i = 1; i <= V; i ++) {
        gap[dis[i]] ++;
    }
}
int isap(int u, int flow) {
    int flow_now = 0;
    if (u == T) return flow;
    for (int &j = ecur[u], v; j; j = e[j].next) {
        if (e[j].c && dis[v = e[j].y] == dis[u] - 1) {
            int f = isap(v, min(e[j].c, flow - flow_now));
            flow_now += f, e[j].c -= f, e[j ^ 1].c += f;
            if (flow == flow_now || dis[S] >= V) return flow_now;
        }
    }
    if (!-- gap[dis[u]]) dis[S] = V;
    ++ gap[++ dis[u]];
    ecur[u] = elast[u];
    return flow_now;
}

int main() {
    scanf("%d%d", &N, &L);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d%d", &a[i].l, &a[i].r, &a[i].c);
        b[++ B] = a[i].l, b[++ B] = ++ a[i].r;
    }
    sort(b + 1, b + 1 + B);
    B = unique(b + 1, b + 1 + B) - b - 1;
    E = 2, S = B + 1, T = S + 1;
    int cnt = 0;
    for (int i = 1; i <= N; i ++) {
        int l = lower_bound(b + 1, b + 1 + B, a[i].l) - b;
        int r = lower_bound(b + 1, b + 1 + B, a[i].r) - b;
        bc[l] ++, bc[r] --;
        if (a[i].c == 1) {
            bv[l] ++, bv[r] --;
        } else if (a[i].c == -1) {
            cnt ++;
            add_edge(S, l, 1);
            add_edge(r, T, 1);
            a[i].c = E;
            add_edge(l, r, 1);
        }
    }
    add_edge(T, S, cnt, cnt);
    S = T + 1, V = T = S + 1;
    for (int i = 1; i <= B; i ++) {
        bc[i] += bc[i - 1], bv[i] += bv[i - 1];
        if (i < B) add_edge(i, i + 1, (bc[i] >> 1) - bv[i], (bc[i] + 1 >> 1) - bv[i]);
    }
    int Sio = 0;
    for (int i = 1; i <= B + 2; i ++) {
        if (fio[i] > 0) add_edge(S, i, fio[i]), Sio += fio[i];
        else if (fio[i] < 0) add_edge(i, T, -fio[i]);
    }
    int flow = 0;
    for (bfs(); dis[S] <= V; flow += isap(S, INF32));
    if (flow != Sio) return printf("-1\n"), 0;
    for (int i = 1; i <= N; i ++) {
        int c = a[i].c <= 2 ? a[i].c : e[a[i].c].c;
        printf("%d%c", c, i < N ? ' ' : '\n');
    }
    return 0;
}