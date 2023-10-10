#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x1080e);
int pid;
char fn[1000];

void gen_old() {
    for (int i = 1; i <= 100; i ++) {
        sprintf(fn, "data_old/%d.in", i);
        FILE *f = fopen(fn, "r");
        if (!f) continue;
        fclose(f);
        sprintf(fn, "std.exe < data_old/%d.in > data_old/%d.out", i, i);
        system(fn);
    }
}

const int MAX_N = 1000 + 5;
int N, M, D;
int kc[MAX_N], ks[MAX_N], b[MAX_N];
vector<int> ka[MAX_N];

const int MAX_V = 5000 + 5;
const int MAX_E = 50000 + 5;
int S, T, E, Flow;
int elast[MAX_V], ecur[MAX_V], dis[MAX_V], gap[MAX_V];
struct Edge {
    int y, c, next;
} e[MAX_E];

void add_edge(int x, int y, int c) {
    e[E].y = y, e[E].c = c, e[E].next = elast[x], elast[x] = E ++;
    e[E].y = x, e[E].c = 0, e[E].next = elast[y], elast[y] = E ++;
}
void bfs() {
    for (int i = 1; i <= T; i ++) ecur[i] = elast[i];
    for (int i = 1; i <= T; i ++) dis[i] = T;
    static int q[MAX_V], qh, qt;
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
    for (int i = 0; i <= T; i ++) gap[i] = 0;
    for (int i = 1; i <= T; i ++) gap[dis[i]] ++;
}
int isap(int u, int flow) {
    int flow_now = 0;
    if (u == T) return flow;
    for (int &j = ecur[u], v; j; j = e[j].next) {
        if (e[j].c && dis[u] == dis[v = e[j].y] + 1) {
            int f = isap(v, min(flow - flow_now, e[j].c));
            flow_now += f, e[j].c -= f, e[j ^ 1].c += f;
            if (flow == flow_now || dis[S] >= T) return flow_now;
        }
    }
    if (!-- gap[dis[u]]) dis[S] = T;
    ++ gap[++ dis[u]], ecur[u] = elast[u];
    return flow_now;
}

bool check() {
    E = 2, S = N + D + 1, T = S + 1;
    for (int i = 1; i <= T; i ++) elast[i] = 0;
    for (int i = 1; i <= N; i ++) {
        add_edge(S, i, 1);
    }
    for (int i = 1; i <= M; i ++) {
        for (int j: ka[i]) {
            add_edge(j, N + ks[i], 1);
        }
    }
    for (int i = 1; i <= D; i ++) {
        add_edge(N + i, T, b[i]);
    }
    Flow = 0;
    for (bfs(); dis[S] < T; Flow += isap(S, 1e9));
    return Flow == N;
}

void gen_one(int N_, int M_, int D_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");


    if (D != D_ || D >= N) {
        N = N_, M = M_, D = D_;
        int C = 1000;
        for (int i = 1; i <= M; i ++) {
            kc[i] = Rand() % C + 1;
            ks[i] = Rand() % D + 1;
            ka[i].clear();
        }
        for (int i = 1; i <= D; i ++) {
            b[i] = 0;
        }
        int k_ = 8 + Rand() % 8;
        for (int i = 1; i <= N; i ++) {
            int k = 1 + Rand() % k_;
            for (; k < M && Rand() % 5; k ++);
            vector<int> s;
            for (int j; k --; ) {
                do {
                    j = Rand() % M + 1;
                } while (ka[j].size() && ka[j].back() == i || ka[j].size() >= 10);
                ka[j].push_back(i);
                s.push_back(ks[j]);
            }
            b[s[Rand() % (int)s.size()]] ++;
        }
        for (int i = 1; i <= M; i ++) {
            if (ka[i].empty()) {
                int j = Rand() % N + 1;
                ka[i].push_back(j);
            }
        }
        for (int i = 1; i <= D * 0.1; i ++) {
            int j = Rand() % D + 1;
            b[j] = Rand() % (C - b[j] + 1) + b[j];
        }
        for (int i = 1; i <= D; i ++) b[i] = max(b[i], 1);
    } else if (D < N && pid % 4 == 0) {
        while (1) {
            int j = Rand() % D + 1;
            if (b[j] == 1) continue;
            b[j] --;
            if (!check()) break;
        }
    } else {
        int sb = 0;
        for (int i = 1; i <= D; i ++) sb += b[i];
        if (D < N) {
            sb -= Rand() % max(1, sb / 8);
        }
        while (sb --) {
            int j = Rand() % D + 1;
            if (b[j] == 1) continue;
            b[j] --;
            if (!check()) break;
        }
    }

    fprintf(f, "%d %d %d\n", N, M, D);
    for (int i = 1; i <= M; i ++) {
        fprintf(f, "%d %d %d", kc[i], ks[i], (int)ka[i].size());
        assert(1 <= ks[i] && ks[i] <= D);
        assert(1 <= kc[i] && kc[i] <= 1000);
        assert(1 <= ka[i].size() && ka[i].size() <= N);
        for (int j: ka[i]) {
            fprintf(f, " %d", j);
            assert(1 <= j && j <= N);
        }
        sort(ka[i].begin(), ka[i].end());
        for (int j = 1; j < (int)ka[i].size(); j ++) {
            assert(ka[i][j - 1] < ka[i][j]);
        }
        
        fprintf(f, "\n");
    }
    for (int i = 1; i <= D; i ++) {
        fprintf(f, "%d\n", b[i]);
        assert(1 <= b[i] && b[i] <= 1000);
    }

    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    // gen_old();

    gen_one(100, 1000, 1);
    gen_one(100, 1000, 1);
    gen_one(100, 1000, 1);
    gen_one(100, 1000, 1);

    gen_one(100, 1000, 2);
    gen_one(100, 1000, 2);
    gen_one(100, 1000, 2);
    gen_one(100, 1000, 2);

    gen_one(100, 1000, 3);
    gen_one(100, 1000, 3);
    gen_one(100, 1000, 3);
    gen_one(100, 1000, 3);

    gen_one(100, 1000, 5);
    gen_one(100, 1000, 5);
    gen_one(100, 1000, 5);
    gen_one(100, 1000, 5);

    gen_one(100, 1000, 10);
    gen_one(100, 1000, 10);
    gen_one(100, 1000, 10);
    gen_one(100, 1000, 10);

    gen_one(100, 1000, 30);
    gen_one(100, 1000, 30);
    gen_one(100, 1000, 30);
    gen_one(100, 1000, 30);

    gen_one(100, 1000, 50);
    gen_one(100, 1000, 50);
    gen_one(100, 1000, 50);
    gen_one(100, 1000, 50);

    gen_one(100, 1000, 66);
    gen_one(100, 1000, 66);
    gen_one(100, 1000, 66);
    gen_one(100, 1000, 66);

    gen_one(100, 1000, 80);
    gen_one(100, 1000, 80);
    gen_one(100, 1000, 80);
    gen_one(100, 1000, 80);

    gen_one(100, 1000, 90);
    gen_one(100, 1000, 90);
    gen_one(100, 1000, 90);
    gen_one(100, 1000, 90);

    gen_one(100, 1000, 100);
    gen_one(100, 1000, 100);
    gen_one(100, 1000, 100);
    gen_one(100, 1000, 100);

    gen_one(100, 1000, 300);
    gen_one(100, 1000, 300);
    gen_one(100, 1000, 300);
    gen_one(100, 1000, 300);

    gen_one(100, 1000, 1000);
    gen_one(100, 1000, 1000);
    gen_one(100, 1000, 1000);
    gen_one(100, 1000, 1000);
}