#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 50 + 5;
const int MAX_V = 100 + 15;
const int MAX_E = 5000 + 5;
const int INF32 = 999999999;

int N, K, fath[MAX_N], son_cnt[MAX_N];
char m[MAX_N][MAX_N];
int S, T, E;
int elast[MAX_V], ecur[MAX_V], dis[MAX_V], gap[MAX_V];
struct Edge {
    int y, c, next;
} e[MAX_E];

void add_edge(int a, int b, int c) {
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
    for (int i = 1; i <= T; i ++) {
        dis[i] = T;
        gap[i] = 0;
        ecur[i] = elast[i];
    }
    gap[0] = 0;
    dis[T] = 0;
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
    for (int i = 1; i <= T; i ++) {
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
            int f = isap(v, min(flow - flow_now, min(flow - flow_now, e[j].c)));
            flow_now += f;
            e[j].c -= f;
            e[j ^ 1].c += f;
            if (flow == flow_now || dis[S] == T) {
                return flow_now;
            }
        }
    }
    if (!-- gap[dis[u]]) {
        dis[S] = T;
    }
    ++ gap[++ dis[u]];
    ecur[u] = elast[u];
    return flow_now;
}

bool check(int level) {
    S = N + N + 1;
    T = S + 1;
    E = 2;
    for (int i = 1; i <= N; i ++) {
        add_edge(S, i, 1);
        if (fath[i]) {
            add_edge(i, fath[i] > N ? T : fath[i] + N, 1);
        } else if (m[0][i] == 'Y') {
            add_edge(i, T, 1);
        } else {
            for (int j = 1; j <= N; j ++) {
                if (m[i][j] == 'Y') {
                    add_edge(i, j + N, 1);
                }
            }
        }
        add_edge(i + N, T, level);
    }
    int flow = 0;
    for (bfs(); dis[S] < T; flow += isap(S, INF32));
    for (int i = 0; i <= T; i ++) {
        elast[i] = 0;
    }
    return flow == N;
}

void solve_min_level() {
    int l = 0, r = N;
    while (l < r) {
        int mid = l + r >> 1;
        if (check(mid)) {
            r = mid;
        } else {
            l = mid + 1;
        }
    }
    K = l;
}

bool check(int I, int L, int R) {
    S = N + N + 2;
    T = S + 1;
    E = 2;
    for (int i = 1; i <= N; i ++) {
        add_edge(S, i, 1);
        if (i == I) {
            for (int j = L; j <= R; j ++) {
                if (m[i][j] == 'Y') {
                    add_edge(i, j + N, 1);
                }
            }
        } else if (fath[i]) {
            add_edge(i, fath[i] > N ? T : fath[i] + N, 1);
        } else if (m[0][i] == 'Y') {
            add_edge(i, T, 1);
        } else {
            for (int j = 1; j <= N; j ++) {
                if (m[i][j] == 'Y') {
                    add_edge(i, j + N, 1);
                }
            }
        }
        add_edge(i + N, T, K);
    }
    int flow = 0;
    for (bfs(); dis[S] < T; flow += isap(S, INF32));
    for (int i = 0; i <= T; i ++) {
        elast[i] = 0;
    }
    return flow == N;
}

void solve_lexorder() {
    for (int i = 1; i <= N; i ++) {
        int cnt = 0;
        for (int j = 1; j <= N; j ++) {
            cnt += m[i][j] == 'Y';
        }
        if (cnt <= 10) { //需要枚举验证的数量较少则暴力枚举验证
            bool ok = false;
            for (int j = 1; j <= N; j ++) {
                if (m[i][j] == 'Y' && son_cnt[j] < K) {
                    fath[i] = j;
                    if (check(K)) {
                        son_cnt[j] ++;
                        ok = true;
                        break;
                    }
                }
            }
            if (!ok) {
                fath[i] = N + 1;
            }
        } else {    //否则二分验证
            int l = 1, r = N + 1;
            while (l < r) {
                int mid = l + r >> 1;
                //fath[i] 在 [l, mid] 之间是否可行
                if (check(i, l, mid)) {
                    r = mid;
                } else {
                    l = mid + 1;
                }
            }
            fath[i] = l;
        }
    }
}

int main() {
    scanf("%d", &N);
    scanf("%s", m[0] + 1);
    for (int i = 1; i <= N; i ++) {
        scanf("%s", m[i] + 1);
        m[i][N + 1] = m[0][i];
    }
    solve_min_level();
    solve_lexorder();
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", fath[i] - 1, i < N ? ' ' : '\n');
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}