#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 80 + 5;
const int MAX_M = 320 + 5;
const int MAX_X = 100 + 5;
const int MAX_V = 200 + 15;
const int MAX_E = 10000 + 5;
const int INF32 = 999999999;
const i64 INF64 = 999999999999999999ll;

int N, M, X, Y;
int Mx, My, cx[MAX_X], cy[MAX_X];
i64 ans;
struct Pig {
    int x, y;
    i64 v;
} a[MAX_N];
struct Rule {
    int d, a, b;
    inline bool operator < (const Rule &r) const {
        if (d >> 1 != r.d >> 1) {
            return d >> 1 < r.d >> 1;
        }
        return a - (d & 1) < r.a - (r.d & 1);
    }
} b[MAX_M];

int K, S, T, V, E, Flow;
i64 Cost, dis[MAX_V];
int fio[MAX_V], elast[MAX_V], pre[MAX_V], inq[MAX_V];
struct Edge {
    int y, cap, next;
    i64 cost;
} e[MAX_E];

inline void add_edge(int a, int b, int cap_d, int cap_u, i64 cost) {
    fio[a] -= cap_d;
    fio[b] += cap_d;
    Cost += cap_d * cost;
    if (cap_u - cap_d) {
        e[E].y = b;
        e[E].cap = cap_u - cap_d;
        e[E].cost = cost;
        e[E].next = elast[a];
        elast[a] = E ++;
        e[E].y = a;
        e[E].cap = 0;
        e[E].cost = -cost;
        e[E].next = elast[b];
        elast[b] = E ++;
    }
}

bool spfa() {
    for (int i = 1; i <= V; i ++) {
        dis[i] = -INF64;
    }
    dis[S] = 0;
    pre[S] = 0;
    queue<int> q;
    q.push(S);
    inq[S] = true;
    while (q.size()) {
        int u = q.front();
        q.pop();
        inq[u] = false;
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (e[j].cap && dis[v] < dis[u] + e[j].cost) {
                dis[v] = dis[u] + e[j].cost;
                pre[v] = j;
                if (!inq[v]) {
                    inq[v] = true;
                    q.push(v);
                }
            }
        }
    }
    if (dis[T] == -INF64) {
        return false;
    }
    int f = K - Flow;
    for (int v = T; v != S; v = e[pre[v] ^ 1].y) {
        f = min(f, e[pre[v]].cap);
    }
    Flow += f;
    Cost += f * dis[T];
    for (int v = T; v != S; v = e[pre[v] ^ 1].y) {
        e[pre[v]].cap -= f;
        e[pre[v] ^ 1].cap += f;
    }
    return Flow < K;
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d%lld", &a[i].x, &a[i].y, &a[i].v);
        cx[a[i].x] ++;
        cy[a[i].y] ++;
        X = max(X, a[i].x);
        Y = max(Y, a[i].y);
    }
    scanf("%d", &M);
    for (int i = 1; i <= M; i ++) {
        char buf[10];
        scanf("%s%d%d", buf, &b[i].a, &b[i].b);
        if (buf[0] == 'L') {
            b[i].d = 0;
            b[i].a = min(b[i].a, X);
        } else if (buf[0] == 'R') {
            b[i].d = 1;
        } else if (buf[0] == 'D') {
            b[i].d = 2;
            b[i].a = min(b[i].a, Y);
        } else {
            b[i].d = 3;
        }
        My += b[i].d >> 1;
    }
    Mx = M - My;
    sort(b + 1, b + 1 + M);
    for (K = N; K >= 1; K --) {
        for (int i = 1; i <= X + Y + 2; i ++) {
            elast[i] = fio[i] = 0;
        }
        E = 2;
        Flow = 0, Cost = 0;
        add_edge(X + Y, X, K, K, 0);

        int ok = 1;
        int cx_min = 0, cx_max = 0;
        for (int x = 1, i = 1; x <= X && ok; x ++) {
            cx_max += cx[x];
            for (; i <= Mx && b[i].a - (b[i].d & 1) == x; i ++) {
                if (b[i].d == 0) {
                    cx_max = min(cx_max, b[i].b);
                } else {
                    cx_min = max(cx_min, K - b[i].b);
                }
            }
            ok &= cx_min <= cx_max;
            if (x < X) {
                add_edge(x + 1, x, cx_min, cx_max, 0);
            }
        }
        ok &= cx_min <= K && K <= cx_max;
        if (!ok) {
            continue;
        }
        
        int cy_min = 0, cy_max = 0;
        for (int y = 1, i = Mx + 1; y <= Y && ok; y ++) {
            cy_max += cy[y];
            for (; i <= M && b[i].a - (b[i].d & 1) == y; i ++) {
                if (b[i].d == 2) {
                    cy_max = min(cy_max, b[i].b);
                } else {
                    cy_min = max(cy_min, K - b[i].b);
                }
            }
            ok &= cy_min <= cy_max;
            if (y < Y) {
                add_edge(X + y, X + y + 1, cy_min, cy_max, 0);
            }
        }
        ok &= cy_min <= K && K <= cy_max;
        if (!ok) {
            continue;
        }
        for (int i = 1; i <= N; i ++) {
            add_edge(a[i].x, X + a[i].y, 0, 1, a[i].v);
        }

        S = X + Y + 1, T = S + 1, V = T;
        int flow0 = 0;
        for (int i = 1; i <= X + Y; i ++) {
            if (fio[i] > 0) {
                flow0 += fio[i];
                add_edge(S, i, 0, fio[i], 0);
            } else if (fio[i] < 0) {
                add_edge(i, T, 0, -fio[i], 0);
            }
        }
        while (spfa());
        if (Flow != flow0) {
            continue;
        }
        ans = max(ans, Cost);
    }
    printf("%lld\n", ans);
    return 0;
}