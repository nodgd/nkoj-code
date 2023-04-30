#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 100000 + 5;
const int INF32 = 1e9;

int N, M, K, S, KK, SS;
vector<int> e[MAX_N];
int dis[MAX_N], gr[MAX_N], id[MAX_N], vis[MAX_N], vis_, q[MAX_N], qh, qt;
vector<vector<int>> res, ans;

void check(int x0, int y0) {
    for (int i = 1; i <= N; i ++) dis[i] = INF32, gr[i] = 0;
    dis[x0] = dis[y0] = qh = 0, qt = 2;
    gr[q[0] = x0] = 1, gr[q[1] = y0] = 0;
    S = 1;
    while (qh != qt) {
        int u = q[qh ++];
        for (int v: e[u]) {
            if (dis[v] > dis[u] + 1) {
                dis[v] = dis[u] + 1;
                gr[v] = gr[u];
                S += gr[v];
                if (S >= (int)ans[0].size()) return;
                q[qt ++] = v;
            }
        }
    }
    res.clear(), res.resize(1);
    for (int i = 1; i <= N; i ++) {
        if (!gr[i]) continue;
        res[0].push_back(i);
        id[i] = res[0].size();
    }
    S = res[0].size();
    if (N % S || S > (int)ans[0].size()) return;
    res.resize(K = N / S);
    for (int k = 1; k < K; k ++) {
        res[k].resize(S);
        for (int i = 0; i < S; i ++) {
            int u = res[k - 1][i], uu = 0;
            for (int v: e[u]) {
                if (!gr[v] && uu) return;
                if (!gr[v] && !uu) uu = v;
            }
            if (!uu || e[u].size() - (k > 1) != e[uu].size() - (k + 1 < K)) return;
            res[k][i] = uu, gr[uu] = k + 1, id[uu] = i + 1;
        }
        for (int i = 0; i < S; i ++) {
            vis_ ++;
            for (int v: e[res[k - 1][i]]) {
                if (gr[v] == k) {
                    vis[id[v]] = vis_;
                }
            }
            for (int v: e[res[k][i]]) {
                if (gr[v] == k + 1 && vis[id[v]] != vis_) {
                    return;
                }
            }
        }
    }
    ans = res;
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d%d", &N, &M);
    if (fscanf(fout, "%d%d", &KK, &SS) != 2 || 1ll * KK * SS != N) {
        quitf(0, "invalid output, line 1");
    }
    for (int i = 1; i <= M; i ++) {
        int x, y;
        fscanf(fin, "%d%d", &x, &y);
        e[x].push_back(y);
        e[y].push_back(x);
    }
    ans.resize(1);
    int x = 1;
    for (int i = 1; i <= N; i ++) {
        x = e[i].size() < e[x].size() ? i : x;
        ans[0].push_back(i);
    }
    for (int y: e[x]) check(x, y);

    if (KK != (int)ans.size()) {
        quitf(0, "wrong answer, line 1");
    }
    res.clear();
    res.resize(KK);
    for (int i = 1; i <= N; i ++) gr[i] = -1;
    for (int k = 0; k < KK; k ++) {
        res[k].resize(SS);
        for (int i = 0, x; i < SS; i ++) {
            if (fscanf(fout, "%d", &x) != 1 || gr[x] >= 0) {
                quitf(0, "invalid output");
            }
            res[k][i] = x, vis[x] = vis_;
            gr[x] = k + 1, id[x] = i + 1;
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    for (int i = 0; i < SS && KK > 1; i ++) {
        vis_ ++;
        int flag = 0;
        for (int v: e[res[0][i]]) {
            if (gr[v] == 2) {
                if (flag || v != res[1][i]) {
                    quitf(0, "wrong answer 1");
                }
                flag |= 1;
            } else if (gr[v] != 1) {
                quitf(0, "wrong answer 2");
            } else {
                vis[id[v]] = vis_;
            }
        }
        if (flag != 1) {
            quitf(0, "wrong answer 3");
        }
        for (int k = 1; k < KK; k ++) {
            if (e[res[k - 1][i]].size() - (k > 1) != e[res[k][i]].size() - (k + 1 < KK)) {
                quitf(0, "wrong answer 4");
            }
            flag = 0;
            for (int v: e[res[k][i]]) {
                if (gr[v] == k) {
                    if ((flag & 1) || v != res[k - 1][i]) {
                        quitf(0, "wrong answer 5");
                    }
                    flag |= 1;
                } else if (k + 1 < KK && gr[v] == k + 2) {
                    if ((flag & 2) || v != res[k + 1][i]) {
                        quitf(0, "wrong answer 6");
                    }
                    flag |= 2;
                } else if (gr[v] != k + 1 || vis[id[v]] != vis_) {
                    quitf(0, "wrong answer 7");
                }
            }
            if (k + 1 < KK && flag != 3 || k + 1 == KK && flag != 1) {
                quitf(0, "wrong answer 8");
            }
        }
    }
    quitf(1, "ok");
    return 0;
}