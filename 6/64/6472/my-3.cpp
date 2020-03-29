#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 80 + 5;
const int MAX_M = 320 + 5;
const int MAX_X = 100 + 5;
const int MAX_V = 200 + 15;
const int MAX_E = 2000 + 5;
const int INF32 = 999999999;
const i64 INF64 = 999999999999999999ll;

int N, X, Y;
struct Pig {
    int x, y;
    i64 v;
} pig[MAX_N];
int M, rule[4][MAX_X];   //rule[0][5]表示L类型ai=5的限制

int K;      //枚举猪的数量
i64 ans;

int S, T, E, Flow;
i64 Cost, dis[MAX_V];
int fio[MAX_V], elast[MAX_V], pre[MAX_V], inq[MAX_V];
struct Edge {
    int y, cap, next;
    i64 cost;
} e[MAX_E];

inline void add_edge(int a, int b, int cap_d, int cap_u, i64 cost) {
    fio[a] -= cap_d;
    fio[b] += cap_d;
    if (cap_d < cap_u) {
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
    //最大费用流，求最长路
    for (int i = 1; i <= T; i ++) {
        dis[i] = -INF64;
    }
    dis[S] = 0;
    inq[S] = true;
    queue<int> q;
    q.push(S);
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
    int f = INF32;
    for (int v = T; v != S; v = e[pre[v] ^ 1].y) {
        f = min(f, e[pre[v]].cap);
    }
    Flow += f;
    Cost += f * dis[T];
    for (int v = T; v != S; v = e[pre[v] ^ 1].y) {
        e[pre[v]].cap -= f;
        e[pre[v] ^ 1].cap += f;
    }
    return true;
}

void solve() {
    S = X + Y + 1;
    T = S + 1;
    for (int i = 1; i <= T; i ++) {
        elast[i] = fio[i] = 0;
    }
    E = 2;
    add_edge(X + Y, X, K, K, 0);    //从max_y到max_x的边
    for (int x = 1; x < X; x ++) {
        int d = rule[1][x + 1];     //R类型限制 下界
        d = d == -1 ? 0 : K - d;
        int u = rule[0][x];         //L类型限制 上界
        u = u == -1 ? INF32 : u;
        if (d > u) {
            return;
        }
        add_edge(x + 1, x, d, u, 0);            //从x+1到x的边
    }
    for (int y = 1; y < Y; y ++) {
        int d = rule[3][y + 1];     //U类型限制 下界
        d = d == -1 ? 0 : K - d;
        int u = rule[2][y];         //D类型限制 上界
        u = u == -1 ? INF32 : u;
        if (d > u) {
            return;
        }
        add_edge(X + y, X + y + 1, d, u, 0);    //从y到y+1的边
    }
    for (int i = 1; i <= N; i ++) {
        add_edge(pig[i].x, X + pig[i].y, 0, 1, pig[i].v);   //猪边
    }
    int flow_0 = 0;
    for (int i = 1; i <= X + Y; i ++) { //超级源超级汇的边
        if (fio[i] > 0) {
            flow_0 += fio[i];
            add_edge(S, i, 0, fio[i], 0);
        } else if (fio[i] < 0) {
            add_edge(i, T, 0, -fio[i], 0);
        }
    }
    Flow = 0;
    Cost = 0;
    while (spfa());
    if (Flow == flow_0) {   //满流，说明找到一种符合题意的偷法
        ans = max(ans, Cost);
    }
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d%lld", &pig[i].x, &pig[i].y, &pig[i].v);
        X = max(X, pig[i].x);
        Y = max(Y, pig[i].y);
    }
    scanf("%d", &M);
    memset(rule, -1, sizeof(rule));
    for (int i = 1; i <= M; i ++) {
        char t[5];
        int a, b;
        scanf("%s%d%d", &t, &a, &b);
        if (t[0] == 'L') {
            rule[0][a] = b;
            X = max(X, a + 1);
        } else if (t[0] == 'R') {
            rule[1][a] = b;
            X = max(X, a);
        } else if (t[0] == 'D') {
            rule[2][a] = b;
            Y = max(Y, a + 1);
        } else if (t[0] == 'U') {
            rule[3][a] = b;
            Y = max(Y, a);
        }
    }
    for (K = 1; K <= N; K ++) {
        solve();
    }
    printf("%lld\n", ans);
    return 0;
}