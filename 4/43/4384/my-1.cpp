#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 200 + 15;
const int MAX_E = 50000 + 5;
const int INF32 = 1e9;
const i64 INF64 = 1e18;

int N, a[MAX_N][3];
int n0, n1, b0[MAX_N], b1[MAX_N];
int S, T, E, Flow;
int elast[MAX_N], pre[MAX_N], inq[MAX_N];
i64 Cost, dis[MAX_N];
struct Edge {
    int y, cap, next;
    i64 cost;
} e[MAX_E];

int decom_count(int x) {
    int k = 0;
    for (; ~x & 1; x >>= 1) {
        k ++;
    }
    for (int i = 3; i * i <= x; i += 2) {
        for (; x % i == 0; x /= i) {
            k ++;
        }
    }
    k += x > 1;
    return k;
}
bool is_prime(int x) {
    if (x <= 1 || x > 2 && (~x & 1)) {
        return false;
    }
    for (int i = 3; i * i <= x; i += 2) {
        if (x % i == 0) {
            return false;
        }
    }
    return true;
}

void add_edge(int x, int y, int cap, i64 cost) {
    e[E].y = y;
    e[E].cap = cap;
    e[E].cost = cost;
    e[E].next = elast[x];
    elast[x] = E ++;
    e[E].y = x;
    e[E].cap = 0;
    e[E].cost = -cost;
    e[E].next = elast[y];
    elast[y] = E ++;
}
bool spfa() {
    for (int i = 1; i <= T; i ++) {
        dis[i] = -INF64;
    }
    queue<int> q;
    q.push(S);
    dis[S] = 0;
    inq[S] = 1;
    while (q.size()) {
        int u = q.front();
        q.pop();
        inq[u] = 0;
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (e[j].cap && dis[v] < dis[u] + e[j].cost) {
                dis[v] = dis[u] + e[j].cost;
                pre[v] = j;
                if (!inq[v]) {
                    inq[v] = 1;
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
    if (dis[T] < 0 && Cost + f * dis[T] < 0) {
        f = Cost / -dis[T];
    }
    if (f == 0) {
        return false;
    }
    Flow += f;
    Cost += f * dis[T];
    for (int v = T; v != S; v = e[pre[v] ^ 1].y) {
        e[pre[v]].cap -= f;
        e[pre[v] ^ 1].cap += f;
    }
    return true;
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i][0]);
    }
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i][1]);
    }
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i][2]);
    }
    S = N + 1, T = S + 1, E = 2;
    for (int i = 1; i <= N; i ++) {
        int k = decom_count(a[i][0]);
        if (~k & 1) {
            b0[++ n0] = i;
            add_edge(S, i, a[i][1], 0);
        } else {
            b1[++ n1] = i;
            add_edge(i, T, a[i][1], 0);
        }
    }
    for (int i = 1; i <= n0; i ++) {
        for (int j = 1; j <= n1; j ++) {
            int x = a[b0[i]][0], y = a[b1[j]][0];
            if (x > y) {
                swap(x, y);
            }
            if (y % x == 0 && is_prime(y / x)) {
                add_edge(b0[i], b1[j], INF32, 1ll * a[b0[i]][2] * a[b1[j]][2]);
            }
        }
    }
    while (spfa());
    printf("%d\n", Flow);
    return 0;
}