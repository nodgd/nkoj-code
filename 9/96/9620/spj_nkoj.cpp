#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 50 + 5;
const int P = 998244353;

int T, N;
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int fath[MAX_N], id[MAX_N], n;
int F, X, Y, Z, S;

int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % P;
        a = 1ll * a * a % P;
    }
    return c;
}

int get_fath(int x) {
    return x == fath[x] ? x : fath[x] = get_fath(fath[x]);
}
void dfs(int u, int fa) {
    for (int i = 1; i <= n; i ++) {
        int x = id[i], y = u, z = get_fath(x), t;
        if (x > y) t = x, x = y, y = t;
        x = power_mod(X, x);
        y = power_mod(Y, y);
        z = power_mod(Z, z);
        S = (S + 1ll * x * y % P * z) % P;
    }
    id[++ n] = u;
    fath[u] = u;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs(v, u);
            fath[v] = u;
        }
    }
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    // fin = fopen("1.in", "r");
    // fout = fopen("1.out", "r");
    if (!fin || !fout) {
        judge_exit(0, "file error");
    }
    
    fscanf(fin, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d%d%d%d", &F, &X, &Y, &Z);
        if (fscanf(fout, "%d", &N) != 1 || N < 1 || N > 50) {
            judge_exit(0, "N error");
        }
        for (int i = 1; i <= N; i ++) {
            fath[i] = i, elast[i] = 0;
        }
        for (int i = 1, j = 1; i < N; i ++) {
            int x, y;
            if (fscanf(fout, "%d%d", &x, &y) != 2) {
                judge_exit(0, "read edge error");
            }
            if (x < 1 || x > N | y < 1 || y > N) {
                judge_exit(0, "vertex id error");
            }
            if (get_fath(x) == get_fath(y)) {
                judge_exit(0, "get_fath error");
            }
            fath[get_fath(x)] = get_fath(y);
            ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
            ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
        }
        n = S = 0;
        dfs(1, 0);
        if (S != F) {
            judge_exit(0, "hash value error");
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        judge_exit(0, "extra output");
    }
    judge_exit(1, "ok");
    return 0;
}