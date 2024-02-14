#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(7736);
int pid;
char fn[10000];

const int MAX_N = 700000 + 5;

void gen_one(int N_, string Ty = "") {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    
    static int N, M, Q;
    static int qk[MAX_N];
    N = N_ - 1 - Rand() % 10;
    M = N_;
    Q = Ty == "k=1" ? N_ : N_ / 5;
    for (int i = 1; i <= Q; i ++) {
        qk[i] = 1;
    }
    for (int i = Q + 1; i <= N_; i ++) {
        int x = Q + 1, y;
        for (int j = 1; j <= 10; j ++) {
            y = Rand() % Q + 1;
            if (i > N_ * 0.9) y = Rand() % min(Q, 10) + 1;
            x = min(x, y);
        }
        qk[x] ++;
    }
    shuffle(qk + 1, qk + Q + 1, Rand);

    static int p[MAX_N];
    static pair<int,int> e[MAX_N];
    for (int i = 1; i <= N; i ++) {
        p[i] = i;
    }
    shuffle(p + 2, p + 1 + N, Rand);
    for (int i = 2; i <= N; i ++) {
        int j = i >> 1;
        if (i > N * 0.25) j = i - 1 - Rand() % 10;
        if (i > N * 0.50) j = Rand() % 1000 ? i - 1 : N * 0.4;
        if (i > N * 0.75) j = Rand() % (i - 1) + 1;
        if (Ty == "line") j = i - 1;
        int x = p[i], y = p[j];
        if (Rand() & 1) swap(x, y);
        e[i - 1] = make_pair(x, y);
    }
    shuffle(e + 1, e + N, Rand);

    static vector<int> edge[MAX_N];
    for (int i = 1; i <= N; i ++) {
        edge[i].clear();
    }
    for (int i = 1; i < N; i ++) {
        int x = e[i].first, y = e[i].second;
        edge[x].push_back(y);
        edge[y].push_back(x);
    }
    static int ver[MAX_N], dfn_, dfn[MAX_N][2];
    static int LG, D, dep[MAX_N], fath[MAX_N][22];
    static vector<int> dv[MAX_N];
    for (int i = 1; i <= M; i ++) {
        ver[i] = 0;
        dfn[i][0] = 0;
        dfn[i][1] = 0;
        for (int j = 0; j < 22; j ++) {
            fath[i][j] = 0;
        }
        dv[i].clear();
    }
    for (int i = 1; i <= M - N; i ++) {
        int j = Rand() % M + 1;
        ver[i] = Rand() % N + 1;
    }
    dfn_ = 0, LG = 0, D = 0;
    function<void(int,int)> dfs = [&] (int u, int fa) {
        dep[u] = dep[fa] + 1;
        dv[dep[u]].push_back(u);
        D = max(D, dep[u]);
        fath[u][0] = fa;
        for (int j = 1; ; j ++) {
            fath[u][j] = fath[fath[u][j - 1]][j - 1];
            if (!fath[u][j]) break;
            LG = max(LG, j);
        }
        for (; ver[dfn_ + 1]; dfn_ ++);
        dfn[u][0] = dfn_ + 1;
        for (int v: edge[u]) {
            if (v != fa && (Rand() & 1)) {
                dfs(v, u);
            }
        }
        for (; ver[dfn_ + 1]; dfn_ ++);
        ver[++ dfn_] = u;
        for (int v: edge[u]) {
            if (v != fa && !dfn[v][0]) {
                dfs(v, u);
            }
        }
        dfn[u][1] = dfn_;
    };
    dfs(1, 0);
    for (; ver[dfn_ + 1]; dfn_ ++);
    fprintf(stderr, "dfn_=%d, LG=%d, D=%d\n", dfn_, LG, D);
    for (int i = 1; i <= 40; i ++) {
        int x = N + 1, y;
        for (int j = 1; j <= 10; j ++) {
            y = Rand() % N + 1;
            x = min(x, y);
        }
        y = Rand() % M + 1;
        ver[y] = p[x];
    }

    fprintf(f, "%d %d %d\n", N, M, Q);
    for (int i = 1; i < N; i ++) {
        assert(1 <= e[i].first && e[i].first <= N);
        assert(1 <= e[i].second && e[i].second <= N);
        fprintf(f, "%d %d\n", e[i].first, e[i].second);
    }
    for (int i = 1; i <= M; i ++) {
        assert(1 <= ver[i] && ver[i] <= N);
        fprintf(f, "%d%c", ver[i], i < M ? ' ' : '\n');
    }
    for (int qid = 1; qid <= Q; qid ++) {
        static int K, ql[MAX_N], qr[MAX_N], qd[MAX_N];
        K = qk[qid];
        for (int j = 1; j <= K; j ++) {
            ql[j] = 0;
            qr[j] = 0;
            qd[j] = 0;
        }
        int K1 = min(K <= 10 ? K * 1.0 : K * 0.9, D * 0.8);
        for (int j = 1; j <= K - K1; j ++) {
            int x = 0, y;
            for (int k = 1; k <= 3; k ++) {
                do {
                    y = Rand() % K + 1;
                } while (ql[y]);
                x = max(x, y);
            }
            if (Rand() % 50) {
                y = Rand() % N + 1;
                ql[x] = dfn[y][0];
                qr[x] = dfn[y][1];
            } else {
                ql[x] = Rand() % M + 1;
                qr[x] = Rand() % M + 1;
                if (ql[x] > qr[x]) swap(ql[x], qr[x]);
            }
        }
        set<int> sd;
        for (int j = 1, d; j <= K1; j ++) {
            do {
                d = Rand() % (int)(D * 0.8) + 1;
            } while (sd.count(d));
            sd.insert(d);
        }
        for (int j = 1; j <= K; j ++) {
            if (ql[j]) continue;
            qd[j] = *sd.begin();
            sd.erase(qd[j]);
        }
        for (int j = K, u = 0; j >= 1; j --) {
            if (ql[j]) continue;
            int d = qd[j];
            if (!u) {
                int k = dv[d].size();
                k = Rand() % k;
                u = dv[d][k];
            } else {
                for (int k = LG; k >= 0; k --) {
                    if (dep[fath[u][k]] >= d) {
                        u = fath[u][k];
                    }
                }
            }
            int l = dfn[u][0], r = dfn[u][1];
            if (Rand() & 1) {
                ql[j] = l;
                qr[j] = r;
            } else {
                ql[j] = l + Rand() % (r - l + 1);
                qr[j] = l + Rand() % (r - l + 1);
                if (ql[j] > qr[j]) swap(ql[j], qr[j]);
            }
        }
        fprintf(f, "%d ", K);
        for (int j = 1; j <= K; j ++) {
            fprintf(f, "%d %d%c", ql[j], qr[j], j < K ? ' ' : '\n');
            assert(1 <= ql[j] && ql[j] <= qr[j] && qr[j] <= M);
        }
    }
    fclose(f);
    sprintf(fn, "std2.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

void gen_bad(int N_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int N = N_;
    int M = N_;
    int Q = 1;
    int K = N_;
    fprintf(f, "%d %d %d\n", N, M, Q);
    for (int i = 1; i < N; i ++) {
        fprintf(f, "%d %d\n", i, i + 1);
    }
    static int ver[MAX_N];
    for (int i = 1; i <= M; i ++) {
        ver[i] = Rand() % N + 1;
        if (i > 3) ver[i] = ver[Rand() % 3 + 1];
        fprintf(f, "%d%c", ver[i], i < M ? ' ' : '\n');
    }
    for (int i = 1; i <= Q; i ++) {
        fprintf(f, "%d ", K);
        for (int j = 1; j <= K; j ++) {
            int l = 1 + Rand() % (M / 10);
            int r = M - Rand() % (M / 10);
            fprintf(f, "%d %d%c", l, r, j < K ? ' ' : '\n');
        }
    }
    fclose(f);
    sprintf(fn, "std2.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(7e5, "line");
    gen_one(7e5, "k=1");
    gen_one(1e5);
    gen_one(7e5);
    gen_bad(7e5);
    return 0;
}