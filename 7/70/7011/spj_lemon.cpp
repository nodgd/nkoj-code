#include <cstdio>
#include <cstdlib>
#include <cstring>

const int MAX_N = 200000 + 5;

FILE *fin, *fout, *fsco, *frep;
int full_score;

void judge_exit(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    exit(0);
}

int N, Q;
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int fath[MAX_N], siz[MAX_N], dep[MAX_N];
int son[MAX_N], anc[MAX_N], dfn[MAX_N][2], dfn_, id[MAX_N];
int px, py, K, p[MAX_N];
char buf[1 << 20];

void dfs_tcp_1(int u, int fa) {
    fath[u] = fa;
    siz[u] = 1;
    dep[u] = dep[fa] + 1;
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fa) {
            dfs_tcp_1(v, u);
            siz[u] += siz[v];
            son[u] = siz[son[u]] < siz[v] ? v : son[u];
        }
    }
}
void dfs_tcp_2(int u, int anc_) {
    anc[u] = anc_;
    dfn[u][0] = ++ dfn_;
    id[dfn_] = u;
    if (son[u]) {
        dfs_tcp_2(son[u], anc_);
    }
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fath[u] && v != son[u]) {
            dfs_tcp_2(v, v);
        }
    }
    dfn[u][1] = dfn_;
}
inline bool check_ancestor(int u, int anc_) {
    return dfn[anc_][0] < dfn[u][0] && dfn[u][1] <= dfn[anc_][1];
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
inline int get_anc_under(int u, int anc_) {
    int v = id[dfn[anc_][0] + 1];
    if (u == v || check_ancestor(u, v)) return v;
    for (; fath[anc[u]] != anc_; u = fath[anc[u]]);
    return anc[u];
}

void quick_sort_by_dep(int u[], int l, int r) {
    int i = l, j = r, m = u[l + r >> 1], t;
    while (i <= j) {
        for (; dep[u[i]] < dep[m]; i ++);
        for (; dep[u[j]] > dep[m]; j --);
        if (i <= j) {
            t = u[i], u[i] = u[j], u[j] = t;
            i ++, j --;
        }
    }
    if (l < j) quick_sort_by_dep(u, l, j);
    if (i < r) quick_sort_by_dep(u, i, r);
}
bool solve_one() {
    fscanf(fin, "%d", &K);
    for (int i = 1; i <= K; i ++) {
        fscanf(fin, "%d", &p[i]);
    }
    quick_sort_by_dep(p, 1, K);
    if (p[K] == 1) {
        return 1;
    }
    int x = fath[p[K]], y = fath[p[K]], z = fath[p[K]];
    for (int i = K - 1; i >= 1; i --) {
        int u = p[i] == x ? x : check_ancestor(x, p[i]) ? get_anc_under(x, p[i]) : fath[p[i]];
        if (u == z || u == y || u == x || check_ancestor(u, z) && 
            (check_ancestor(y, u) || check_ancestor(x, u))) {
            ;
        } else if (y == z) {
            if (!check_ancestor(u, z)) {
                y = u, z = get_lca(z, u);
            } else if (check_ancestor(x, get_anc_under(u, z))) {
                return 0;
            } else {
                y = u;
            }
        } else {
             if (check_ancestor(u, y)) {
                y = u;
            } else {
                return 0;
            }
        }
    }
    return 1;
}

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    fscanf(fin, "%d%d", &N, &Q);
    for (int i = 1, j = 1; i < N; i ++) {
        int x, y;
        fscanf(fin, "%d%d", &x, &y);
        ey[j] = y;
        enext[j] = elast[x];
        elast[x] = j ++;
        ey[j] = x;
        enext[j] = elast[y];
        elast[y] = j ++;
    }
    dfs_tcp_1(1, 0);
    dfs_tcp_2(1, 1);

    for (int ii = 1; ii <= Q; ii ++) {
        int res = solve_one();

        if (fscanf(fout, "%s\n", buf) != 1) {
            sprintf(buf, "output too short in line %d", ii);
            judge_exit(0, buf);
        }
        int len = strlen(buf);
        if (res == 0) {
            if (len != 2 || strcmp(buf, "NO")) {
                sprintf(buf, "expect 'NO' but find '%c%c'", buf[0], buf[1]);
                judge_exit(0, buf);
            }
        }
        if (res == 1) {
            if (len != 3 && strcmp(buf, "YES")) {
                sprintf(buf, "expect 'YES' buf find '%c%c%c'", buf[0], buf[1], buf[2]);
                judge_exit(0, buf);
            }
            if (fscanf(fout, "%d%d", &px, &py) != 2) {
                judge_exit(0, "expect '%d %d' after 'YES'");
            }
            for (int i = 1; i <= K; i ++) {
                int dis = get_dis(p[i], px, py);
                if (dis > 1) {
                    sprintf(buf, "node %d is too far from path %d-%d", p[i], px, py);
                    judge_exit(0, buf);
                }
            }
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        judge_exit(0, "output too much");
    }
    judge_exit(full_score, "ok");
    return 0;
}