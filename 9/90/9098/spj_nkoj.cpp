#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

FILE *fin, *fout;
char buf[1000];
void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

typedef long long i64;
struct Point {
    int x, y;
    Point() : x(0), y(0) {}
    Point(int x_, int y_) : x(x_), y(y_) {}
};
Point operator - (const Point &a, const Point &b) {
    return Point(a.x - b.x, a.y - b.y);
}
i64 operator * (const Point &a, const Point &b) {
    return 1ll * a.x * b.y - 1ll * b.x * a.y;
}
// check a-b and c-d
bool check_intersect(const Point &a, const Point &b, const Point &c, const Point &d) {
    i64 ta = (c - a) * (d - a);
    ta = ta > 0 ? 1 : ta < 0 ? -1 : 0;
    i64 tb = (d - b) * (c - b);
    tb = tb > 0 ? 1 : tb < 0 ? -1 : 0;
    if (ta * tb <= 0) return false;
    i64 tc = (a - c) * (b - c);
    tc = tc > 0 ? 1 : tc < 0 ? -1 : 0;
    i64 td = (b - d) * (a - d);
    td = td > 0 ? 1 : td < 0 ? -1 : 0;
    if (tc * td <= 0) return false;
    return true;
}

const int MAX_N = 1000 + 5;

int N;
vector<int> ea[MAX_N], eb[MAX_N];
Point p[MAX_N], seg[MAX_N];
int fath[MAX_N], siz[MAX_N];
vector<int> ga, gb;

int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}
void dfs_center(int u, int fa, vector<int> e[], vector<int> &g) {
    int ms = 0;
    siz[u] = 1;
    for (int v: e[u]) {
        if (v != fa) {
            dfs_center(v, u, e, g);
            siz[u] += siz[v];
            ms = max(ms, siz[v]);
        }
    }
    ms = max(ms, N - siz[u]);
    if (ms << 1 <= N) g.push_back(u);
}
string dfs_bracket(int u, int fa, vector<int> e[]) {
    vector<string> ss;
    for (int v: e[u]) {
        if (v != fa) {
            ss.push_back(dfs_bracket(v, u, e));
        }
    }
    sort(ss.begin(), ss.end());
    string s = "(";
    for (string &t: ss) s += t;
    s += ")";
    return s;
}

int main() {
    fin = fopen("input.txt", "r");
    if (!fin) {
        judge_exit(0, "file error");
    }
    fscanf(fin, "%d", &N);
    for (int i = 1; i < N; i ++) {
        int x, y;
        fscanf(fin, "%d%d", &x, &y);
        ea[x].push_back(y);
        ea[y].push_back(x);
    }
    for (int i = 0; i < N; i ++) {
        fscanf(fin, "%d%d", &p[i].x, &p[i].y);
    }
    fclose(fin);


    fout = fopen("output.txt", "r");
    if (!fout) {
        judge_exit(0, "file error");
    }
    for (int i = 0; i < N; i ++) {
        fath[i] = i;
    }
    for (int i = 1; i < N; i ++) {
        int x, y;
        if (fscanf(fout, "%d%d", &x, &y) != 2 || 
            x < 0 || x >= N || y < 0 || y >= N || x == y) {
            sprintf(buf, "edge[%d]: invalid", i);
            judge_exit(0, buf);
        }
        seg[i].x = x, seg[i].y = y;
        eb[x].push_back(y);
        eb[y].push_back(x);
        x = get_fath(x);
        y = get_fath(y);
        if (x == y) {
            sprintf(buf, "edge[%d]: not tree", i);
            judge_exit(0, buf);
        }
        fath[x] = y;
    }
    
    for (int i = 1; i < N; i ++) {
        for (int j = i + 1; j < N; j ++) {
            if (check_intersect(p[seg[i].x], p[seg[i].y], p[seg[j].x], p[seg[j].y])) {
                sprintf(buf, "intersect: edge[%d] and edge[%d]", i, j);
                judge_exit(0, buf);
            }
        }
    }

    dfs_center(0, 0, ea, ga);
    dfs_center(0, 0, eb, gb);
    if (ga.size() != gb.size()) {
        judge_exit(0, "tree not same");
    }
    
    string sa = dfs_bracket(ga.front(), ga.front(), ea);
    for (int x: gb) {
        string sb = dfs_bracket(x, x, eb);
        if (sa == sb) {
            judge_exit(1, "accepted");
        }
    }
    judge_exit(0, "tree not same");
    return 0;
}