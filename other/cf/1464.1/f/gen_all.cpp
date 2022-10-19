#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x1464F);
int pid;
char fn[1000];

const int MAX_N = 200000 + 5;

int N, Q, D;
pair<int,int> e[MAX_N];
pair<int,pair<int,int>> d[MAX_N];

void gen_write() {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d %d\n", N, Q);
    shuffle(e + 1, e + N, Rand);
    static int p[MAX_N];
    for (int i = 1; i <= N; i ++) {
        p[i] = i;
    }
    shuffle(p + 1, p + 1 + N, Rand);
    for (int i = 1; i < N; i ++) {
        int x = e[i].first, y = e[i].second;
        if (Rand() & 1) swap(x, y);
        fprintf(f, "%d %d\n", p[x], p[y]);
    }
    for (int i = 1; i <= Q; i ++) {
        int op = d[i].first, x = d[i].second.first, y = d[i].second.second;
        if (op == 1 || op == 2) {
            if (Rand() & 1) swap(x, y);
            fprintf(f, "%d %d %d\n", op, p[x], p[y]);
        } else {
            fprintf(f, "%d %d\n", op, x);
        }
    }
    fclose(f);
    sprintf(fn, "my-1.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}
function<int(int,int)> init() {
    static vector<int> edge[MAX_N];
    static int f[MAX_N], fath[MAX_N], siz[MAX_N], dep[MAX_N], son[MAX_N], anc[MAX_N];
    for (int i = 1; i <= N; i ++) {
        edge[i].clear();
    }
    for (int i = 1; i < N; i ++) {
        int x = e[i].first, y = e[i].second;
        edge[x].push_back(y);
        edge[y].push_back(x);
    }
    D = 0;
    function<void(int,int)> dfs_tcp_1 = [&] (int u, int fa) {
        fath[u] = fa, siz[u] = 1, dep[u] = dep[fa] + 1;
        son[u] = f[u] = 0;
        for (int v: edge[u]) {
            if (v != fa) {
                dfs_tcp_1(v, u);
                D = max(D, f[u] + f[v] + 1);
                f[u] = max(f[u], f[v] + 1);
                siz[u] += siz[v];
                son[u] = siz[son[u]] < siz[v] ? v : son[u];
            }
        }
    };
    dfs_tcp_1(1, 0);
    function<void(int,int)> dfs_tcp_2 = [&] (int u, int anc_) {
        anc[u] = anc_;
        if (son[u]) dfs_tcp_2(son[u], anc_);
        for (int v: edge[u]) {
            if (v != fath[u] && v != son[u]) {
                dfs_tcp_2(v, v);
            }
        }
    };
    dfs_tcp_2(1, 1);
    function<int(int,int)> get_lca = [&] (int u, int v) {
        while (anc[u] != anc[v]) {
            if (dep[anc[u]] > dep[anc[v]]) {
                u = fath[anc[u]];
            } else {
                v = fath[anc[v]];
            }
        }
        return dep[u] < dep[v] ? u : v;
    };
    return get_lca;
}

void gen1(int N_, int Q_) {
    N = N_, Q = Q_;
    for (int i = 1; i < N; i ++) {
        int x = i + 1;
        int y = Rand() % (x - 1) + 1;
        e[i] = make_pair(x, y);
    }
    init();
    vector<pair<int,int>> s;
    for (int i = 1; i <= Q; i ++) {
        int op = Rand() % 3 + 1, x, y;
        if (s.empty()) op = 1;
        if (op == 1) {
            x = Rand() % N + 1;
            y = Rand() % N + 1;
            s.push_back(make_pair(x, y));
        } else if (op == 2) {
            int j = Rand() % (int)s.size();
            x = s[j].first, y = s[j].second;
            if (Rand() & 1) swap(x, y);
            s[j] = s.back(), s.pop_back();
        } else {
            x = Rand() % D, y = 0;
            if (Rand() % 30 == 0) x = Rand() % N + 1;
        }
        d[i] = make_pair(op, make_pair(x, y));
    }
    gen_write();
}
void gen2(int N_, int Q_) {
    int t = Rand() % 100 + 1;
    for (int i = 1; i < N; i ++) {
        int x = i + 1;
        int y = i;
        if (Rand() % t == 0) {
            y = 1;
            t = Rand() % 100 + 1;
        }
        e[i] = make_pair(x, y);
    }
    function<int(int,int)> get_lca = init();
    vector<pair<int,int>> s;
    for (int i = 1; i <= Q; i ++) {
        int op = Rand() % 3 + 1, x, y, t;
        if (s.empty()) op = 1;
        if (op == 1) {
            if (Rand() % 10 == 0) {
                do {
                    x = Rand() % N + 1;
                    y = x + Rand() % 300;
                    t = get_lca(x, y);
                    t = t == x || t == y;
                } while (y > N || !t);
            } else {
                do {
                    x = Rand() % N + 1;
                    y = Rand() % N + 1;
                } while (get_lca(x, y) != 1);
            }
            s.push_back(make_pair(x, y));
        } else if (op == 2) {
            int j = Rand() % (int)s.size();
            x = s[j].first, y = s[j].second;
            if (Rand() & 1) swap(x, y);
            s[j] = s.back(), s.pop_back();
        } else {
            x = Rand() % D, y = 0;
            if (Rand() % 30 == 0) x = Rand() % N + 1;
        }
        d[i] = make_pair(op, make_pair(x, y));
    }
    gen_write();
}
void gen3(int N_, int Q_) {
    int n = N * 0.3;
    for (int i = 1; i < N; i ++) {
        int x = i + 1, y;
        if (x <= n) y = x - 1;
        else if (x <= n * 2) y = x - n;
        else if (x <= n * 3) y = x - n;
        else y = Rand() % (x - 1) + 1;
        e[i] = make_pair(x, y);
    }
    function<int(int,int)> get_lca = init();
    vector<pair<int,int>> s;
    for (int i = 1; i <= Q; i ++) {
        int op = Rand() % 3 + 1, x, y;
        if (s.empty()) op = 1;
        if (op == 1) {
            if (i <= Q * 0.05) {
                do {
                    x = Rand() % n + 1;
                    y = Rand() % n + 1;
                    if (x > y) swap(x, y);
                } while (x > n / 2 || y <= n / 2);
            } else {
                do {
                    x = Rand() % (N - n) + n + 1;
                    y = x + Rand() % 50 + 1;
                } while (y > N);
            }
            s.push_back(make_pair(x, y));
        } else if (op == 2) {
            int j = Rand() % (int)s.size();
            for (; j && Rand() % 3 == 0; j >>= 1);
            x = s[j].first, y = s[j].second;
            if (Rand() & 1) swap(x, y);
            s[j] = s.back(), s.pop_back();
        } else {
            x = Rand() % D, y = 0;
            if (Rand() % 30 == 0) x = Rand() % N + 1;
        }
        d[i] = make_pair(op, make_pair(x, y));
    }
    gen_write();
}
void gen4(int N_, int Q_) {
    int n = N * 0.9;
    for (int i = 1; i < N; i ++) {
        int x = i + 1, y;
        if (x <= n) y = x - 1;
        else y = Rand() & 1 ? 1 : n;
        e[i] = make_pair(x, y);
    }
    function<int(int,int)> get_lca = init();
    vector<pair<int,int>> s;
    for (int i = 1; i <= Q; i ++) {
        int op = Rand() % 3 + 1, x, y;
        if (s.empty()) op = 1;
        if (op == 1) {
            if (i <= Q * 0.05) {
                do {
                    x = Rand() % n + 1;
                    y = Rand() % n + 1;
                    if (x > y) swap(x, y);
                } while (x > n / 2 || y <= n / 2);
            } else {
                do {
                    x = Rand() % (N - n) + n + 1;
                    y = x + Rand() % 50 + 1;
                } while (y > N);
            }
            s.push_back(make_pair(x, y));
        } else if (op == 2) {
            int j = Rand() % (int)s.size();
            for (; j && Rand() % 3 == 0; j >>= 1);
            x = s[j].first, y = s[j].second;
            if (Rand() & 1) swap(x, y);
            s[j] = s.back(), s.pop_back();
        } else {
            x = Rand() % D, y = 0;
            if (Rand() % 30 == 0) x = Rand() % N + 1;
        }
        d[i] = make_pair(op, make_pair(x, y));
    }
    gen_write();
}

int main() {
    gen1(200000, 200000);
    gen2(200000, 200000);
    gen3(200000, 200000);
    gen4(200000, 200000);
    return 0;
}