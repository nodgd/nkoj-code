#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <vector>
// #include <ctime>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    // printf("clock=%d\n", clock());
    exit(0);
}
void quitf_eof(int sco, const char* rep) {
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(sco, rep);
}

typedef long long u64;
const int MAX_N = 1000000 + 5;
const int cnt_tree[30] = {0,1,0,0,0,0,0,1,1,3,6,15,29,67,139,310,667,1480,3244,7241,16104,36192,};

int N, M, B;
int vis[MAX_N];
pair<int,int> edge[MAX_N];
vector<int> e[MAX_N], ver;

int solve_ans() {
    if (N == 6) return 6;
    int n = N, m = N;
    for (int i = 1; i <= 21; i ++) {
        int ci = cnt_tree[i];
        if (i * ci <= n) {
            n -= i * ci;
            m -= ci;
        } else {
            m -= n / i;
            break;
        }
    }
    return m;
}

void dfs(int u) {
    ver.push_back(u);
    vis[u] = 1;
    for (int v: e[u]) {
        if (!vis[v]) {
            dfs(v);
        }
    }
}
u64 solve_block() {
    int n = ver.size();
    if (n > 21 * 2) {
        printf("n=%d\n", n);
        quitf(0, "wrong answer, big block");
    }

    auto f = [] (u64 x) -> u64 {
        x ^= x << 5;
        x ^= x >> 17;
        x ^= x << 11;
        return x;
    };

    static u64 ha[MAX_N], ha_[MAX_N];
    for (int x: ver) ha[x] = 1;
    for (int i = 1; i < n; i ++) {
        for (int x: ver) {
            ha_[x] = f(ha[x]);
        }
        for (int x: ver) {
            ha[x] = 1;
            for (int y: e[x]) {
                ha[x] += ha_[y];
            }
        }
    }

    u64 res = 0;
    vector<u64> tmp;
    for (int x: ver) {
        res += f(f(ha[x]));
        tmp.push_back(ha[x]);
    }
    sort(tmp.begin(), tmp.end());
    for (int i = 1; i < n; i ++) {
        if (tmp[i - 1] == tmp[i]) {
            quitf(0, "wrong answer, bad block");
        }
    }
    ver.clear();
    return res;
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    // 先把N读进来
    fscanf(fin, "%d", &N);
    fclose(fin);

    // 检查YES和NO
    if (fscanf(fout, "%s", buf) != 1) {
        quitf(0, "read YES of NO failed");
    }
    if (2 <= N && N <= 5) {
        if (strcmp(buf, "NO")) {
            quitf(0, "wrong answer, expect NO");
        }
        quitf_eof(1, "ok, NO");
    }
    if (strcmp(buf, "YES")) {
        quitf(0, "wrong answer, expect YES");
    }

    // 读M，与正确答案比较
    if (fscanf(fout, "%d", &M) != 1) {
        quitf(0, "invalid output, M");
    }
    int Mans = solve_ans();
    if (M != Mans) {
        quitf(0, "wrong answer, M");
    }

    // 读图，检查是否是简单图
    for (int i = 1, j = 1; i <= M; i ++) {
        int x = 0, y = 0;
        if (fscanf(fout, "%d%d", &x, &y) != 2 ||
            x < 1 || x > N || y < 1 || y > N || x == y) {
            quitf(0, "invalid edge");
        }
        if (x > y) swap(x, y);
        edge[i] = make_pair(x, y);
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }

    // 建图，每个连通块算Hash
    sort(edge + 1, edge + 1 + M);
    for (int i = 1; i <= M; i ++) {
        if (i > 1 && edge[i] == edge[i - 1]) {
            quitf(0, "wrong answer, not simple graph");
        }
        int x = edge[i].first, y = edge[i].second;
        e[x].push_back(y);
        e[y].push_back(x);
    }
    vector<u64> tmp;
    for (int i = 1; i <= N; i ++) {
        if (vis[i]) continue;
        dfs(i);
        u64 t = solve_block();
        tmp.push_back(t);
    }
    sort(tmp.begin(), tmp.end());
    for (int i = 1; i < (int)tmp.size(); i ++) {
        if (tmp[i - 1] == tmp[i]) {
            quitf(0, "wrong answer, same block");
        }
    }

    quitf(1, "ok, YES");
    return 0;
}