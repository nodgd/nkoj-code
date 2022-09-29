int ans = 0x0;

#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    exit(0);
}

const int MAX_N = 2500 + 5;

int N;
char e[MAX_N][MAX_N];
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int fath[MAX_N], f[MAX_N], max_dis;

inline void umax(int &a, int b) {
    a = a < b ? b : a;
}
int get_fath(int x) {
    return x == fath[x] ? x : fath[x] = get_fath(fath[x]);
}
void dfs(int u, int fa) {
    f[u] = 0;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs(v, u);
            umax(max_dis, f[u] + f[v] + 1);
            umax(f[u], f[v] + 1);
        }
    }
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        judge_exit(0, "file error");
    }

    fscanf(fin, "%d", &N);
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%s", e[i] + 1);
    }
    fclose(fin);
    
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
    }
    for (int i = 1, j = 1; i < N; i ++) {
        int x, y;
        if (fscanf(fout, "%d%d", &x, &y) != 2 ||
            x < 1 || x > N || y < 1 || y > N || get_fath(x) == get_fath(y)) {
            judge_exit(0, "read x,y");
        }
        fath[get_fath(x)] = get_fath(y);
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    dfs(1, 0);
    if (max_dis != ans) {
        judge_exit(0, "wrong answer");
    }
    if (fscanf(fout, "%s", buf) != -1) {
        judge_exit(0, "extra output");
    }
    judge_exit(1, "ok");
    return 0;
}