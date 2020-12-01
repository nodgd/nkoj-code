#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int N, Q, SK, MK;
int a[MAX_N];
vector<int> K;
vector<int> ne[MAX_N];

int fath[MAX_N], siz[MAX_N], dep[MAX_N], son[MAX_N], anc[MAX_N];
int dfn[MAX_N], dfn_, id[MAX_N], vis[MAX_N], vis_;
int p[MAX_N];

void dfs_tcp_1(int u, int fa) {
    fath[u] = fa;
    siz[u] = 1;
    dep[u] = dep[fa] + 1;
    for (int v: ne[u]) {
        if (v != fa) {
            dfs_tcp_1(v, u);
            siz[u] += siz[v];
            son[u] = siz[son[u]] < siz[v] ? v : son[u];
        }
    }
}
void dfs_tcp_2(int u, int anc_) {
    anc[u] = anc_;
    dfn[u] = ++ dfn_;
    id[dfn_] = u;
    if (son[u]) {
        dfs_tcp_2(son[u], anc_);
    }
    for (int v: ne[u]) {
        if (v != fath[u] && v != son[u]) {
            dfs_tcp_2(v, v);
        }
    }
}
inline int get_lca(int u, int v) {
    while (anc[u] != anc[v]) {
        if (dep[anc[u]] > dep[anc[v]]) {
            u = fath[anc[u]];
        } else {
            v = fath[anc[v]];
        }
    }
    return dep[u] < dep[v] ? u : v;
}
inline int get_dis(int u, int v) {
    int x = get_lca(u, v);
    return dep[u] + dep[v] - dep[x] * 2;
}
inline int get_dis(int x, int u, int v) {
    return get_dis(x, u) + get_dis(x, v) - get_dis(u, v) >> 1;
}
inline int go_up(int u, int d) {
    while (dep[u] - dep[anc[u]] < d) {
        d -= dep[u] - dep[anc[u]] + 1;
        u = fath[anc[u]];
    }
    d = dep[u] - dep[anc[u]] - d;
    return id[dfn[anc[u]] + d];
}

int main(int argc, char* argv[]) {
    srand(time(0));
    freopen(argv[1], "w", stdout);
    N = Q = SK = 200000;
    MK = N;

    if (3 <= MK) {
        K.push_back(3), SK -= 3;
    }
    K.push_back(2), SK -= 2;
    K.push_back(1), SK -= 1;
    if (N / 5 <= MK) {
        K.push_back(N / 5), SK -= N / 5;
    }
    for (int i = Q - K.size(); i >= 1 && SK; i --) {
        double x = (rand() << 15 | rand()) / (double)((1 << 30) - 1) / i * 2;
        x = min(x, 1.);
        if (i == 1) x = 1;
        int k = SK * x;
        k = max(k, 2);
        if (k <= 3) {
            for (; k < SK && rand() % 6; k ++);
        }
        if (SK - k < 2) k = SK;
        if (k > N) k = N;

        k = min(min(k, MK), SK);

        SK -= k;
        K.push_back(k);
    }
    Q = K.size();

    int sk = 0, mk = 0;
    for (int k: K) {
        sk += k;
        mk = max(mk, k);
    }
    fprintf(stderr, "sk=%d, mk=%d\n", sk, mk);

    printf("%d %d\n", N, Q);
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        a[i] = a[j], a[j] = i;
    }
    for (int i = 2; i <= N; i ++) {
        int j = i >> 1;
        if (i > N * 0.25) j = i - 1 - rand() % 5;
        if (i > N * 0.50) j = 1 + rand() % 5;
        if (i > N * 0.75) j = (rand() << 15 | rand()) % (i - 1) + 1;
        
        printf("%d %d\n", a[j], a[i]);
        ne[a[i]].push_back(a[j]);
        ne[a[j]].push_back(a[i]);
    }
    dfs_tcp_1(1, 0);
    dfs_tcp_2(1, 1);
    for (int i = 1; i <= N; i ++) {
        // fprintf(stderr, "i=%d, fath=%d, dep=%d, anc=%d\n", i, fath[i], dep[i], anc[i]);
        ne[i].push_back(i);
    }
    for (int ii = 1; ii <= Q; ii ++) {
        int k = K[ii - 1];
        while (1) {
            vis_ ++;
            if (ii <= 6) {
                fprintf(stderr, "ii=%d, k=%d, vis_=%d\n", ii, k, vis_);
            }
            int u = (rand() << 15 | rand()) % N + 1;
            int v = (rand() << 15 | rand()) % N + 1;
            if (k >= N / 5) {
                u = a[(rand() << 15 | rand()) % (N / 4) + 1];
                v = a[N / 2];
            }
            int w = get_lca(u, v);
            int du = dep[u] - dep[w];
            int dv = dep[v] - dep[w];
            int r;
            // fprintf(stderr, "u=%d,v=%d,w=%d, du=%d,dv=%d\n", u, v, w, du, dv);
            for (int i = 1, x; i <= k; i ++) {
                r = 0;
                do {
                    if (++ r == 100000) break;
                    int d = (rand() << 15 | rand()) % (du + dv + 1);
                    x = d <= du ? go_up(u, d) : go_up(v, du + dv - d);
                    int j = (rand() << 15 | rand()) % (int)ne[x].size();
                    x = ne[x][j];
                    // fprintf(stderr, "    x=%d\n", x);
                } while (vis[x] == vis_);
                if (r == 1000) break;
                // fprintf(stderr, "    x=%d\n", x);
                p[i] = x;
                vis[x] = vis_;
            }
            // fprintf(stderr, "r=%d\n", r);
            if (r == 1000) continue;
            if (ii % 5 == 0) {
                int x;
                do {
                    x = (rand() << 15 | rand()) % N + 1;
                } while (vis[x] == vis_);
                p[rand() % k + 1] = x;
            }

            printf("%d ", k);
            for (int i = 1; i <= k; i ++) {
                printf("%d%c", p[i], i < k ? ' ' : '\n');
            }
            break;
        }
    }
    return 0;
}