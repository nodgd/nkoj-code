#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>
#include <cmath>

int n, m;
struct Edge {
    int to, nxt, w;
} e[400005];
int head[200005], k[200005], b[200005], tot;
bool vis[200005], exact[200005], flag;
double val[200005], res;
struct Node {
    int k, b;
    inline bool operator < (const Node a) const {return b < a.b;}
};
std::vector<Node> vec;
inline void AddEdge(const int u, const int v, const int w) {
    e[++ tot].to = v, e[tot].w = w, e[tot].nxt = head[u], head[u] = tot;
}

bool dfs(const int u) {
    vis[u] = true;
    vec.push_back(Node{k[u], b[u]});
    for (int i(head[u]); i; i = e[i].nxt) {
        int v(e[i].to), k0(-k[u]), b0(e[i].w - b[u]);
        if (vis[v]) {
            if (k[v] == k0 && b[v] == b0) continue;
            if (k[v] == k0 && b[v] != b0) return false;
            if (flag && 1.0 * (b[v] - b0) / (k0 - k[v]) != res) return false;
            res = 1.0 * (b[v] - b0) / (k0 - k[v]);
            flag = true;
        } else {
            k[v] = k0, b[v] = b0;
            if (!dfs(v)) return false;
        }
    }
    return true;
}
void dfs2(const int u) {
    exact[u] = true;
    val[u] = k[u] * res + b[u];
    for (int i(head[u]); i; i = e[i].nxt)
        if (!exact[e[i].to]) dfs2(e[i].to);
}

int main() {
    freopen("input.txt", "r", stdin);
    for (int i(1); i <= m; ++ i) {
        int u, v, w;
        scanf("%d%d%d", &u, &v, &w);
        AddEdge(u, v, w), AddEdge(v, u, w);
    }
    int std_ans = 1;
    for (int i(1); i <= n; ++ i)
        if (!vis[i]) {
            vec.clear();
            flag = false, k[i] = 1;
            if (!dfs(i)) {
                std_ans = 0;
                break;
            }
            if (flag) {dfs2(i); continue;}
            for (int j(0); j < vec.size(); ++ j)
                if (vec[j].k > 0) vec[j].b = -vec[j].b;
            std::sort(vec.begin(), vec.end());
            res = vec[vec.size() - 1 >> 1].b;
            dfs2(i);
        }
    fclose(stdin);


    freopen("output.txt", "r", stdin);    
    static char buf[1 << 20];
    if (scanf("%s", buf) != 1 || strlen(buf) > 3) {puts("0"); return 0;}
    if (std_ans == 1 && strcmp(buf, "YES") != 0) {puts("0"); return 0;}
    if (std_ans == 0 && strcmp(buf, "NO") != 0) {puts("0"); return 0;}
    if (std_ans == 1) {
        double sum, sum2(0), x;
        for (int i(1); i <= n; ++ i) {
            if (scanf("%lf", &x) != 1) {puts("0"); return 0;}
            if (fabs(x - val[i]) > 1e-6) {puts("0"); return 0;}
            sum += x, sum2 += val[i];
        }
        if (fabs(sum - sum2) > 1e-6) {puts("0"); return 0;}
    }
	puts("1");
    fclose(stdin);
    return 0;
}