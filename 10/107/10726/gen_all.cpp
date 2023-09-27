#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x10726);
int pid;
char fn[1000];

const int MAX_N = 100000 + 5; 
const int MAX_K = 300000 + 5;

int N, Q, K;
pair<int,int> edge[MAX_N];
vector<int> e[MAX_N];
int A, B, D, dis[2][MAX_N];

void dfs(int u, int fa, int d[]) {
    d[u] = d[fa] + 1;
    for (int v: e[u]) {
        if (v != fa) {
            dfs(v, u, d);
        }
    }
}

void gen_one(int N_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_;
    fprintf(f, "%d\n", N);
    static int p[MAX_N];
    for (int i = 1; i <= N; i ++) p[i] = i;
    shuffle(p + 1, p + 1 + N, Rand);
    for (int i = 2; i <= N; i ++) {
        int x = i, y = i >> 1;
        if (i > N * 0.25) y = Rand() % 3 + 1;
        if (i > N * 0.50) y = i - 1;
        if (i > N * 0.75) y = Rand() % (i - 1) + 1;
        if (Rand() & 1) swap(x, y);
        edge[i - 1] = make_pair(p[x], p[y]);
    }
    shuffle(edge + 1, edge + N, Rand);
    for (int i = 1; i <= N; i ++) e[i].clear();
    for (int i = 1; i < N; i ++) {
        int x = edge[i].first;
        int y = edge[i].second;
        fprintf(f, "%d %d\n", x, y);
        e[x].push_back(y);
        e[y].push_back(x);
    }
    
    for (int i = 1; i <= N; i ++) {
        dis[0][i] = dis[1][i] = 0;
    }
    dfs(1, 0, dis[0]);
    for (int i = A = 1; i <= N; i ++) {
        if (dis[0][A] < dis[0][i]) A = i;
    }
    dfs(A, 0, dis[0]);
    for (int i = B = 1; i <= N; i ++) {
        if (dis[0][B] < dis[0][i]) B = i;
    }
    dfs(B, 0, dis[1]);
    D = dis[0][B];
    
    int Q = N / 2;
    int SK = N_ * 3;
    static int K_[MAX_N * 3];
    for (int i = 1; i <= Q; i ++) K_[i] = 2;
    for (int i = Q * 2 + 1; i <= SK; i ++) {
        int j = Rand() % Q + 1;
        if (Rand() & 1) j = Rand() % min(Q, 5) + 1;
        K_[j] ++;
    }

    fprintf(f, "%d\n", Q);
    for (int qid = 1; qid <= Q; qid ++) {
        K = K_[qid];
        fprintf(f, "%d\n", K);
        for (int i = 1; i <= K; i ++) {
            int v = Rand() % N + 1, d = 0;
            int dm = max(dis[0][v], dis[1][v]);
            for (int j = 1; j <= K / 2 && j <= 3; j ++) {
                int d_ = Rand() % dm;
                d = max(d, d_);
            }
            if (K > N * 0.1 && Rand() % (K / 5)) {
                for (d = dm; d && Rand() % (qid + 1); d --);
            }
            fprintf(f, "%d %d\n", v, d);
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(100);
    gen_one(1e5);
    return 0;
}