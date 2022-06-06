#include <bits/stdc++.h>

using namespace std;

////////////////////////////////////////////////////////////////////////////////////////////////////

mt19937 Rand(0x9420A);

const int MAX_N = 70 + 5;

namespace GEN_TREE {
    const int T = 100000;
    const int MAX_T = T + 5;
    const int SUM_N = 2e6;

    struct Edge {
        int x, y;
    };
    struct Tree {
        int n;
        Edge e[MAX_N];
        void star() {
            for (int i = 1; i < n; i ++) {
                e[i].x = i + 1;
                e[i].y = 1;
            }
        }
        void line() {
            for (int i = 1; i < n; i ++) {
                e[i].x = i + 1;
                e[i].y = i;
            }
        }
        void binary() {
            for (int i = 1; i < n; i ++) {
                e[i].x = i + 1;
                e[i].y = e[i].x >> 1;
            }
        }
        void star_line() {
            for (int i = 1; i < n; i ++) {
                e[i].x = i + 1;
                e[i].y = Rand() & 7 ? i : 1;
            }
        }
        void random() {
            for (int i = 1; i < n; i ++) {
                e[i].x = i + 1;
                e[i].y = Rand() % i + 1;
            }
        }
        void shuffle() {
            static int p[MAX_N];
            for (int i = 1; i <= n; i ++) {
                p[i] = i;
            }
            ::shuffle(p + 1, p + 1 + n, Rand);
            for (int i = 1; i < n; i ++) {
                e[i].x = p[e[i].x];
                e[i].y = p[e[i].y];
                if (Rand() & 1) {
                    swap(e[i].x, e[i].y);
                }
            }
            ::shuffle(e + 1, e + n, Rand);
        }
        void print() {
            printf("%d\n", n);
            for (int i = 1; i < n; i ++) {
                printf("%d %d\n", e[i].x, e[i].y);
            }
        }
    } tr[MAX_T];

    int vis[MAX_N], tp[MAX_T];

    void main() {
        for (int i = 1; i <= SUM_N; i ++) {
            int j = i;
            while (j > T || tr[j].n == 70) {
                j = Rand() * Rand() % T + 1;
            }// 故意不均匀
            tr[j].n ++;
        }
        for (int i = 1; i <= T; i ++) {
            int n = tr[i].n;
            vis[n] ++;
            if (vis[n] <= 2) {
                tr[i].star();
            } else if (vis[n] <= 4) {
                tr[i].line();
            } else if (vis[n] <= 6) {
                tr[i].binary();
            } else if (vis[n] <= 8) {
                tr[i].star_line();
            } else {
                tr[i].random();
            }
            if (Rand() & 3) {
                tr[i].shuffle();
            }
        }
        ::shuffle(tr + 1, tr + 1 + T, mt19937(0x9420B));
    }
}
using GEN_TREE::Edge;
using GEN_TREE::Tree;

////////////////////////////////////////////////////////////////////////////////////////////////////

FILE *fin, *fout;
char buf[1 << 20];
void judge_exit(double sco, const char* rep) {
    printf("%.10lf\n", sco);
    // printf("%s\n", rep);
    // printf("clock=%d\n", clock());
    exit(0);
}
Tree ta, tb;
int T, fath[MAX_N];

int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}

namespace CHECK_TREE {
    int N, E;
    int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
    int siz[MAX_N], ne[MAX_N << 1];
    vector<int> gc;

    void add_edge(int x, int y) {
        E ++, ey[E] = y, enext[E] = elast[x], elast[x] = E;
        E ++, ey[E] = x, enext[E] = elast[y], elast[y] = E;
    }
    void clear() {
        for (int i = 1; i <= N; i ++) {
            elast[i] = 0;
        }
        gc.clear();
        E = 0;
    }
    void dfs_gc(int u, int fa) {
        siz[u] = 1;
        int ms = 0;
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (v != fa) {
                dfs_gc(v, u);
                siz[u] += siz[v];
                ms = max(ms, siz[v]);
            }
        }
        ms = max(ms, N - siz[u]);
        if (ms << 1 <= N) {
            gc.push_back(u);
        }
    }
    void split_sort(vector<Edge> &sv, int l, int r) {
        if (r - l <= 1) {
            return;
        }
        Edge st[MAX_N];
        int n0 = l, n1, n2;
        for (int i = l; i < r; i ++) {
            if (!sv[i].y) {
                st[n0 ++] = sv[i];
            }
        }
        n1 = n0;
        for (int i = l; i < r; i ++) {
            if (sv[i].y && (~sv[i].y & 1)) {
                st[n1 ++] = sv[i];
            }
        }
        n2 = n1;
        for (int i = l; i < r; i ++) {
            if (sv[i].y & 1) {
                st[n2 ++] = sv[i];
            }
        }
        for (int i = l; i < r; i ++) {
            sv[i] = (Edge) {st[i].x, ne[st[i].y]};
        }
        if (n1 - n0 > 1) {
            split_sort(sv, n0, n1);
        }
        if (n2 - n1 > 1) {
            split_sort(sv, n1, n2);
        }
    }
    void dfs_brackets(int u, int fa) {
        vector<Edge> sv;
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (v != fa) {
                dfs_brackets(v, u);
                sv.push_back((Edge){v << 1, v << 1});
            }
        }
        split_sort(sv, 0, sv.size());
        int la = u << 1;
        for (Edge &p: sv) {
            ne[la] = p.x;
            la = p.x +1;
            p.y = p.x;
        }
        ne[la] = u << 1 | 1;
        ne[u << 1 | 1] = 0;
    }
    string to_brackets(int r) {
        string s = "";
        dfs_brackets(r, 0);
        for (int i = r << 1; i; i = ne[i]) {
            s += i & 1 ? ')' : '(';
        }
        return s;
    }

    int main() {
        N = ta.n;
        if (N != tb.n) {
            return 0;
        }

        for (int i = 1; i < N; i ++) {
            add_edge(ta.e[i].x, ta.e[i].y);
        }
        dfs_gc(1, 0);
        int gc_a = gc.size();
        if (gc_a < 1 || gc_a > 2) {
            judge_exit(0, "gc_a error");
        }
        string sa = to_brackets(gc[0]);
        clear();
        
        for (int i = 1; i < N; i ++) {
            add_edge(tb.e[i].x, tb.e[i].y);
        }
        dfs_gc(1, 0);
        if (gc.size() < 1 || gc.size() > 2) {
            judge_exit(0, "gc_b error");
        }
        if ((int)gc.size() != gc_a) {
            return 0;
        }
        int res = sa == to_brackets(gc[0]) || gc_a == 2 && sa == to_brackets(gc[1]);
        clear();
        return res;
    }
}

int main() {
    GEN_TREE::main();

    FILE *ftxt = fopen("nodgd_akioi_easy_easy_gogogo.txt", "r");
    if (!ftxt) {
        judge_exit(0, "ftxt not found");
    }
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        judge_exit(0, "fin,fout not found");
    }
    if (fscanf(fin, "decode %d", &T) != 1) {
        judge_exit(0, "read T error");
    }
    fclose(fin);

    int sco = 0;
    for (int i = 1; i <= T; i ++) {
        int n, x, y;
        if (fscanf(fout, "%d", &n) != 1) {
            judge_exit(0, "read n error");
        }
        if (n < 1 || n > 70) {
            judge_exit(0, "n range error");
        }
        tb.n = n;
        for (int j = 1; j <= n; j ++) {
            fath[j] = j;
        }
        for (int j = 1; j < tb.n; j ++) {
            if (fscanf(fout, "%d%d", &x, &y) != 2) {
                judge_exit(0, "read x,y error");
            }
            if (x < 1 || x > n || y < 1 || y > n) {
                judge_exit(0, "x,y range error");
            }
            int fx = get_fath(x);
            int fy = get_fath(y);
            if (fx == fy) {
                judge_exit(0, "get_fath error");
            }
            fath[fx] = fy;
            tb.e[j].x = x;
            tb.e[j].y = y;
        }
        ta = GEN_TREE::tr[i];
        sco += CHECK_TREE::main();
    }
    if (fscanf(fout, "%s", buf) != -1) {
        judge_exit(0, "extra output");
    }
    judge_exit(1.0 * sco / T, "ok");
    return 0;
}