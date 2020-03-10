#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500 + 15;
const int MAX_E = 600000 + 5;
const int INF32 = 999999999;

int N, M;
int S, T, E, fio[MAX_N];
int elast[MAX_N], ecur[MAX_N], dis[MAX_N], gap[MAX_N];
struct Edge {
    int y, c, next;
} e[MAX_E];

inline void add_edge(int a, int b, int c) {
    e[E].y = b;
    e[E].c = c;
    e[E].next = elast[a];
    elast[a] = E ++;
    e[E].y = a;
    e[E].c = 0;
    e[E].next = elast[b];
    elast[b] = E ++; 
}

void bfs() {
    for (int i = 1; i <= N; i ++) {
        dis[i] = N;
        gap[i] = 0;
        ecur[i] = elast[i];
    }
    dis[T] = 0;
    gap[0] = 0;
    queue<int> q;
    q.push(T);
    while (q.size()) {
        int u = q.front();
        q.pop();
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (dis[v] > dis[u] + 1) {
                dis[v] = dis[u] + 1;
                q.push(v);
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        gap[dis[i]] ++;
    }
}

int isap(int u, int flow) {
    if (u == T) {
        return flow;
    }
    int flow_now = 0;
    for (int &j = ecur[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (e[j].c && dis[u] == dis[v] + 1) {
            int f = isap(v, min(flow - flow_now, e[j].c));
            flow_now += f;
            e[j].c -= f;
            e[j ^ 1].c += f;
            if (flow == flow_now || dis[S] == N) {
                return flow_now;
            }
        }
    }
    if (!-- gap[dis[u]]) {
        dis[S] = N;
    }
    ++ gap[++ dis[u]];
    ecur[u] = elast[u];
    return flow_now;
}

int main() {
    scanf("%d%d", &N, &M);
    E = 2;
    add_edge(N, 1, INF32);
    for (int i = 1; i <= M; i ++) {
        int a, b, d, u;
        scanf("%d%d%d%d", &a, &b, &d, &u);
        fio[a] -= d;
        fio[b] += d;
        add_edge(a, b, u - d);
    }
    S = N + 1, T = N + 2;
    int flow0 = 0;  //从超级源S出发的总容量
    for (int i = 1; i <= N; i ++) {
        if (fio[i] > 0) {
            flow0 += fio[i];
            add_edge(S, i, fio[i]);
        } else {
            add_edge(i, T, -fio[i]);
        }
    }
    N += 2; //因为要跑两次最大流，源点汇点都不同，所以总点数不能以S,T来作为标准

    int flow = 0;   //验证可行流
    for (bfs(); dis[S] < N; flow += isap(S, INF32));
    if (flow0 != flow) {
        return -1;
    }

    flow = e[3].c;          //从N到1这条边的实际流量
    e[2].c = e[3].c = 0;    //删掉从N到1的这条边
    for (int j = elast[S]; j; j = e[j].next) {  //删掉超级源S的边
        e[j].c = e[j ^ 1].c = 0;
    }
    for (int j = elast[T]; j; j = e[j].next) {  //删掉超级汇T的边
        e[j].c = e[j ^ 1].c = 0;
    }

    S = 1, T = N - 2;   //以原来的源点和汇点，跑最大流
    for (bfs(); dis[S] < N; flow += isap(S, INF32));
    printf("%d\n", flow);
    return 0;
}