#include <bits/stdc++.h>

using namespace std;

FILE *fin, *fout;
void quitf(const char * str) {
    fprintf(stderr, "%s\n", str);
    exit(0);
}

const int MAX_N = 100000 + 5;
int N, K;
vector<int> edge[MAX_N];

bitset<MAX_N> isp;
int pn, pr[MAX_N];

void init_p() {
    for (int i = 2; i <= N; i ++) {
        isp[i] = 1;
    }
    for (int i = 2; i <= N; i ++) {
        if (isp[i]) {
            pr[++ pn] = i;
        }
        for (int j = 1; j <= pn && i * pr[j] <= N; j ++) {
            isp[i * pr[j]] = 0;
            if (i % pr[j] == 0) {
                break;
            }
        }
    }
}

////////////////////////////////////////////////////////////////
void __0() {
    int md = 0;
    for (int i = 1; i <= N; i ++) {
        md = max(md, (int)edge[i].size());
    }
    fprintf(fout, md <= 2 ? "Yes\n" : "No\n");
}

////////////////////////////////////////////////////////////////
void __1() {
    function<void(int,int)> dfs = [&] (int u, int fa) {
        fprintf(fout, "%d\n", u);
        for (int v: edge[u]) {
            if (v != fa) {
                dfs(v, u);
            }
        }
    };
    fprintf(fout, "{I}\n");
    dfs(1, 0);
}

////////////////////////////////////////////////////////////////
void __2() {
    function<void(int,int)> dfs = [&] (int u, int fa) {
        fprintf(fout, "%d\n", u);
        for (int v: edge[u]) {
            if (v != fa) {
                dfs(v, u);
                fprintf(fout, "%d\n", u);
            }
        }
    };
    fprintf(fout, "<II>\n");
    dfs(1, 0);
}

////////////////////////////////////////////////////////////////
void __3() {
    static int f[MAX_N], ans;
    function<void(int,int)> dfs = [&] (int u, int fa) {
        for (int v: edge[u]) {
            if (v != fa) {
                dfs(v, u);
                ans = max(ans, f[u] + f[v] + 1);
                f[u] = max(f[u], f[v] + 1);
            }
        }
    };
    ans = 0;
    dfs(1, 0); 
    fprintf(fout, "III<=%d\n", ans);
}

////////////////////////////////////////////////////////////////
void __4() {
    static int siz[MAX_N];
    static vector<int> ans;
    function<void(int,int)> dfs = [&] (int u, int fa) {
        int ms = 0;
        siz[u] = 1;
        for (int v: edge[u]) {
            if (v != fa) {
                dfs(v, u);
                siz[u] += siz[v];
                ms = max(ms, siz[v]);
            }
        }
        ms = max(ms, N - siz[u]);
        if (ms << 1 <= N) {
            ans.push_back(u);
        }
    };
    dfs(1, 0);
    sort(ans.begin(), ans.end());
    for (int x: ans) {
        fprintf(fout, "IV::%d\n", x);
    }
}

////////////////////////////////////////////////////////////////
void __5() {
    static int f[MAX_N], ans;
    function<void(int,int)> dfs = [&] (int u, int fa) {
        f[u] = 1;
        for (int v: edge[u]) {
            if (v != fa) {
                dfs(v, u);
                f[u] &= !f[v];
            }
        }
        ans += f[u];
    };
    dfs(1, 0);
    fprintf(fout, "V_ans=%d\n", ans);
    fprintf(fout, "V_str=");
    for (int i = 1; i <= N; i ++) {
        fprintf(fout, "%d", f[i]);
    }
    fprintf(fout, "\n");
}

////////////////////////////////////////////////////////////////
void __6() {
    static int f[MAX_N], ans;
    function<void(int,int)> dfs = [&] (int u, int fa) {
        for (int v: edge[u]) {
            if (v != fa) {
                dfs(v, u);
                if (!f[v] && !f[u]) {
                    ans ++;
                    f[u] = v, f[v] = u;
                }
            }
        }
    };
    dfs(1, 0);
    fprintf(fout, "VI\n");
    fprintf(fout, "%d\n", ans);
    for (int i = 1; i <= N; i ++) {
        if (i < f[i]) {
            fprintf(fout, "%d -- %d\n", i, f[i]);
        }
    }
}

////////////////////////////////////////////////////////////////
void __7() {
    static int siz[MAX_N], son[MAX_N], ans;
    function<void(int,int)> dfs1 = [&] (int u, int fa) {
        siz[u] = 1;
        for (int v: edge[u]) {
            if (v != fa) {
                dfs1(v, u);
                siz[u] += siz[v];
                son[u] = siz[son[u]] < siz[v] ? v : son[u];
            }
        }
        ans += !son[u];
    };
    dfs1(1, 0);
    fprintf(fout, "~~VII~~\n");
    fprintf(fout, "%d\n", ans);
    function<void(int,int)> dfs2 = [&] (int u, int fa) {
        fprintf(fout, "%d%c", u, son[u] ? '_' : '\n');
        if (son[u]) {
            dfs2(son[u], u);
        }
        for (int v: edge[u]) {
            if (v != fa && v != son[u]) {
                dfs2(v, u);
            }
        }
    };
    dfs2(1, 0);
}

////////////////////////////////////////////////////////////////
void __8() {
    static int hei[MAX_N], son[MAX_N], ans;
    function<void(int,int)> dfs1 = [&] (int u, int fa) {
        hei[u] = 1;
        for (int v: edge[u]) {
            if (v != fa) {
                dfs1(v, u);
                if (hei[u] <= hei[v] + 1) {
                    hei[u] = hei[v] + 1;
                    son[u] = v;
                }
            }
        }
        ans += !son[u];
    };
    dfs1(1, 0);
    fprintf(fout, "// VIII //\n");
    fprintf(fout, "%d\n", ans);
    function<void(int,int)> dfs2 = [&] (int u, int fa) {
        fprintf(fout, "%d%c", u, son[u] ? ' ' : '\n');
        if (son[u]) {
            dfs2(son[u], u);
        }
        for (int v: edge[u]) {
            if (v != fa && v != son[u]) {
                dfs2(v, u);
            }
        }
    };
    dfs2(1, 0);

}

////////////////////////////////////////////////////////////////
void __9() {
    static int fath[MAX_N], siz[MAX_N], dep[MAX_N], son[MAX_N], anc[MAX_N];
    function<void(int,int)> dfs1 = [&] (int u, int fa) {
        fath[u] = fa, siz[u] = 1, dep[u] = dep[fa] + 1;
        for (int v: edge[u]) {
            if (v != fa) {
                dfs1(v, u);
                siz[u] += siz[v];
                son[u] = siz[son[u]] < siz[v] ? v : son[u];
            }
        }
    };
    function<void(int,int)> dfs2 = [&] (int u, int anc_) {
        anc[u] = anc_;
        if (son[u]) {
            dfs2(son[u], anc_);
        }
        for (int v: edge[u]) {
            if (v != fath[u] && v != son[u]) {
                dfs2(v, v);
            }
        }
    };
    function<int(int,int)> get = [&] (int u, int v) {
        while (anc[u] != anc[v]) {
            if (dep[anc[u]] > dep[anc[v]]) {
                u = fath[anc[u]];
            } else {
                v = fath[anc[v]];
            }
        }
        return dep[u] < dep[v] ? u : v;
    };
    dfs1(1, 0);
    dfs2(1, 1);
    init_p();
    fprintf(fout, "algorithm_id=IX\n");
    for (int i = 2, x = 0; i <= N; i ++) {
        if (!isp[i]) continue;
        if (x) {
            int y = get(x, i);
            fprintf(fout, "(%d,%d)=%d\n", x, i, y);
        }
        x = i;
    }
}

////////////////////////////////////////////////////////////////
void __10() {
    static int fath[MAX_N], siz[MAX_N], dep[MAX_N], son[MAX_N], anc[MAX_N];
    function<void(int,int)> dfs1 = [&] (int u, int fa) {
        fath[u] = fa, siz[u] = 1, dep[u] = dep[fa] + 1;
        for (int v: edge[u]) {
            if (v != fa) {
                dfs1(v, u);
                siz[u] += siz[v];
                son[u] = siz[son[u]] < siz[v] ? v : son[u];
            }
        }
    };
    function<void(int,int)> dfs2 = [&] (int u, int anc_) {
        anc[u] = anc_;
        if (son[u]) {
            dfs2(son[u], anc_);
        }
        for (int v: edge[u]) {
            if (v != fath[u] && v != son[u]) {
                dfs2(v, v);
            }
        }
    };
    function<int(int,int)> get = [&] (int u, int v) {
        while (anc[u] != anc[v]) {
            if (dep[anc[u]] > dep[anc[v]]) {
                u = fath[anc[u]];
            } else {
                v = fath[anc[v]];
            }
        }
        return dep[u] < dep[v] ? u : v;
    };
    dfs1(1, 0);
    dfs2(1, 1);
    init_p();
    fprintf(fout, "[[X]]\n");
    for (int i = 2, x = 0; i <= N; i ++) {
        if (isp[i]) continue;
        if (x) {
            int y = get(x, i);
            int dis = dep[x] + dep[i] - dep[y] * 2;
            fprintf(fout, "    %d\n", dis);
        }
        fprintf(fout, "[%d]\n", i);
        x = i;
    }
}

////////////////////////////////////////////////////////////////
int main(int argc, char* argv[]) {
    if (argc != 1 && argc != 3) {
        quitf("Parameter error");
    }
    fin = fopen(argc == 1 ? "tree.in" : argv[1], "r");
    if (!fin) {
        quitf("Input file not found");
    }
    if (fscanf(fin, "%d", &N) != 1 || N < 1 || N > 1e5) {
        quitf("Invalid input: N");
    }
    static int fath[MAX_N];
    function<int(int)> get_fath = [&] (int x) {
        return x == fath[x] ? x : fath[x] = get_fath(fath[x]);
    };
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
    }
    for (int i = 1; i < N; i ++) {
        int x, y;
        if (fscanf(fin, "%d%d", &x, &y) != 2 || 
            x < 1 || x > N || y < 1 || y > N || 
            get_fath(x) == get_fath(y)) {
            quitf("Invalid input: x, y");
        }
        fath[get_fath(x)] = get_fath(y);
        edge[x].push_back(y);
        edge[y].push_back(x);
    }
    if (fscanf(fin, "%d", &K) != 1 || K < 0 || K > 10) {
        quitf("Invalid input: K");
    }
    fout = fopen(argc == 1 ? "tree.out" : argv[2], "w");
    for (int i = 1; i <= N; i ++) {
        sort(edge[i].begin(), edge[i].end());
    }

    switch (K) {
    case 0: __0(); break;
    case 1: __1(); break;
    case 2: __2(); break;
    case 3: __3(); break;
    case 4: __4(); break;
    case 5: __5(); break;
    case 6: __6(); break;
    case 7: __7(); break;
    case 8: __8(); break;
    case 9: __9(); break;
    case 10: __10(); break;
    }
    
    fclose(fin);
    fclose(fout);
    return 0;
}