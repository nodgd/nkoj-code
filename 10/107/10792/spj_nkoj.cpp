#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <vector>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    printf("%s\n", rep);
    exit(0);
}

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, fin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}

typedef long long i64;
const int MAX_N = 100000 + 5;
const int V_MAX = 100000;

int T, N;
int ax[MAX_N], av[MAX_N];
vector<int> divisor[MAX_N], dall, ans_p;
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int dfn[MAX_N][2], dfn_, ans_d;
i64 ans, Ans, f[MAX_N];

void init_divisor() {
    for (int i = 2; i <= V_MAX; i ++) {
        for (int j = i; j <= V_MAX; j += i) {
            divisor[j].push_back(i);
        }
    }
}
void dfs_solve(int u, int fa) {
    auto &d = divisor[ax[u]];
    int m = d.size();
    vector<i64> g(m, 0);
    for (int i = 0; i < m; i ++) {
        g[i] = f[d[i]];
    }
    dfn[u][0] = ++ dfn_;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs_solve(v, u);
        }
    }
    for (int i = 0; i < m; i ++) {
        f[d[i]] = max(f[d[i]], g[i] + av[u]);
    }
    dfn[u][1] = dfn_;
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    
    init_divisor();
    for (T = read_int(); T --; ) {
        N = read_int();
        for (int i = 1, j = 1; i < N; i ++) {
            int x = read_int(), y = read_int();
            ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
            ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
        }
        for (int i = 1; i <= N; i ++) {
            ax[i] = read_int(), av[i] = read_int();
            for (int d: divisor[ax[i]]) {
                dall.push_back(d);
            }
        }

        int ans_k = 0;
        if (fscanf(fout, "%lld%d%d", &ans, &ans_d, &ans_k) != 3 ||
            ans_d <= 1 || ans_d > V_MAX || ans % ans_d || ans_k < 0 || ans_k > N) {
            quitf(0, "invalid output, ans ans_d ans_k");
        }
        ans_p.resize(ans_k);
        for (int i = 0; i < ans_k; i ++) {
            if (fscanf(fout, "%d", &ans_p[i]) != 1 ||
                ans_p[i] < 1 || ans_p[i] > N || ax[ans_p[i]] % ans_d != 0) {
                quitf(0, "invalid output, ans_p");
            }
        }
        
        dfs_solve(1, 0);
        for (int d: dall) {
            Ans = max(Ans, f[d] * d);
            f[d] = 0;
        }
        if (Ans != ans) {
            quitf(0, "wrong answer, ans != Ans");
        }
        sort(ans_p.begin(), ans_p.end(), [] (int x, int y) {
            return dfn[x][0] < dfn[y][0];
        });
        for (int i = 1; i < ans_k; i ++) {
            if (dfn[ans_p[i - 1]][1] >= dfn[ans_p[i]][0]) {
                quitf(0, "wrong answer, ans_p");
            }
        }
        
        ans = ans_d = Ans = dfn_ = 0;
        for (int i = 1; i <= N; i ++) elast[i] = 0;
        dall.clear();
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}