#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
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
typedef unsigned long long u64;

namespace Subtask1 {
    const int MAX_N = 10 + 5;
    const int MAX_M = 20 + 5;
    int N, M, S, T;
    int elast[MAX_N], vis[MAX_N];
    struct Edge {
        int y, z, next;
    } e[MAX_M];
    vector<int> ans;

    bool dfs_conn(int u, int eset) {
        if (u == T) {
            return true;
        }
        vis[u] = eset;
        for (int j = elast[u], v; j; j = e[j].next) {
            if ((eset >> j & 1) && vis[v = e[j].y] != eset && dfs_conn(v, eset)) {
                return true;
            }
        }
        return false;
    }
    void dfs_edge(int i, int eset, int esum) {
        if (i == 0) {
            ans.push_back(esum);
        } else {
            dfs_edge(i - 1, eset, esum + e[i].z);
            if (!dfs_conn(S, eset | 1 << i)) {
                dfs_edge(i - 1, eset | 1 << i, esum);
            }
        }
    }
    void main(int N_, int M_, int S_, int T_, int K, int e0[][3]) {
        N = N_, M = M_, S = S_, T = T_;
        for (int i = 1; i <= M; i ++) {
            e[i].y = e0[i][1];
            e[i].z = e0[i][2];
            e[i].next = elast[e0[i][0]];
            elast[e0[i][0]] = i;
        }
        dfs_edge(M, 0, 0);
        sort(ans.begin(), ans.end());
        for (int i = 0; i < K && i < (int)ans.size(); i ++) {
            printf("%d\n", ans[i]);
        }
        if ((int)ans.size() < K) {
            printf("-1\n");
        }
    }    
}

namespace Subtask2 {
    const int MAX_N = 150000 + 5;
    int N, id[MAX_N];
    pair<int,int> a[MAX_N];
    i64 ans0;
    priority_queue<pair<i64,int>, vector<pair<i64,int>>, greater<pair<i64,int>>> pq;
    void main(int N_, int M, int S, int T, int K, int e[][3]) {
        for (int i = 1; i <= N_; i ++) {
            if (i != S && i != T) {
                id[i] = ++ N;
            }
        }
        for (int i = 1; i <= M; i ++) {
            if (e[i][0] == S) {
                a[id[e[i][1]]].first = e[i][2];
            } else {
                a[id[e[i][0]]].second = e[i][2];
            }
        }
        for (int i = 1; i <= N; i ++) {
            if (a[i].first < a[i].second) {
                swap(a[i].first, a[i].second);
            }
            ans0 += a[i].second;
            a[i].first -= a[i].second;
        }
        sort(a + 1, a + 1 + N);
        printf("%lld\n", ans0);
        pq.push(make_pair((i64)a[1].first, 1 << 1));
        for (int k = 2; k <= K; k ++) {
            if (pq.empty()) {
                printf("-1\n");
                break;
            }
            pair<i64,int> t = pq.top();
            pq.pop();
            printf("%lld\n", ans0 + t.first);
            int i = t.second >> 1;
            if (~t.second & 1) {
                pq.push(make_pair(t.first + a[i].second, i << 1 | 1));
                if (i < N) {
                    pq.push(make_pair(t.first - a[i].first + a[i + 1].first, i + 1 << 1));
                    pq.push(make_pair(t.first + a[i + 1].first, i + 1 << 1));
                }
            } else {
                pq.push(make_pair(t.first + a[i + 1].first, i + 1 << 1));
            }
        }
    }
}

string to_string(const vector<int> &v) {
    string s = "{";
    for (int x: v) {
        s += to_string(x) + ",";
    }
    s += "}";
    return s;
}

namespace Subtask3 {
    const int MAX_N = 50 + 5;
    const int MAX_E = 3000 + 5;
    const int INF32 = 1e9;
    const int MAX_G = 100 + 5;

    int dis0[MAX_N][MAX_N];
    int N, M, S, T, (*e)[3];
    int Scur, Tcur, elast[MAX_N], ey[MAX_E], ec[MAX_E], enext[MAX_E];
    int q[MAX_N], ecur[MAX_N], dis[MAX_N], gap[MAX_N];
    int vis[MAX_N], vis_;

    struct HeapNode {
        int ans, from, id;
        HeapNode(int ans_, int from_, int id_) {
            ans = ans_;
            from = from_;
            id = id_;
        }
        bool operator < (const HeapNode &p) const {
            return ans > p.ans;
        }
    };
    priority_queue<HeapNode> pq;

    struct Graph {
        int ans;
        char es[MAX_E];

        void bfs_isap() {
            for (int i = 0; i <= N; i ++) {
                gap[i] = 0;
            }
            for (int i = 1; i <= N; i ++) {
                ecur[i] = elast[i];
                dis[i] = dis0[Tcur][i];
                gap[dis[i]] ++;
            }
            return;

            for (int i = 1; i <= N; i ++) {
                dis[i] = N;
                gap[i] = 0;
            }
            dis[Tcur] = gap[0] = 0;
            q[0] = Tcur;
            for (int qh = 0, qt = 1; qh != qt; ) {
                int u = q[qh ++];
                for (int j = elast[u], v; j; j = enext[j]) {
                    if (ec[j ^ 1] && dis[v = ey[j]] > dis[u] + 1) {
                        dis[v] = dis[u] + 1;
                        q[qt ++] = v;
                    }
                }
            }
            for (int i = 1; i <= N; i ++) {
                ecur[i] = elast[i];
                gap[dis[i]] ++;
            }
        }
        int dfs_isap(int u, int flow) {
            if (u == Tcur) {
                return flow;
            }
            int flow_now = 0;
            for (int &j = ecur[u], v; j; j = enext[j]) {
                if (ec[j] && dis[u] == dis[v = ey[j]] + 1) {
                    int f = dfs_isap(v, min(ec[j], flow - flow_now));
                    flow_now += f, ec[j] -= f, ec[j ^ 1] += f;
                    if (flow == flow_now) {
                        return flow_now;
                    }
                }
            }
            if (!-- gap[dis[u]]) {
                dis[Scur] = N;
            }
            ++ gap[++ dis[u]];
            ecur[u] = elast[u];
            return flow_now;
        }
        void build_edge() {
            ans = 0;
            for (int i = 1, j = 2; i <= M; i ++, j += 2) {
                if (es[i] == '.') {
                    ec[j] = e[i][2];
                    ec[j + 1] = 0;
                } else if (es[i] == 'y') {
                    ec[j] = ec[j + 1] = 0;
                    ans += e[i][2];
                } else {
                    ec[j] = INF32, ec[j + 1] = 0;
                }
            }
        }
        int run_maxflow(int s, int t, int flow_limit) {
            Scur = s, Tcur = t;
            int flow = 0;
            for (bfs_isap(); flow < flow_limit && dis[Scur] <= N; ) {
                flow += dfs_isap(Scur, flow_limit - flow);
            }
            return flow;
        }
        void dfs_vis(int u) {
            vis[u] = vis_;
            for (int j = elast[u], v; j; j = enext[j]) {
                if (ec[j] && vis[v = ey[j]] != vis_) {
                    dfs_vis(v);
                }
            }
        }
        void get_cut_edge() {
            vis_ ++;
            dfs_vis(S);
            for (int i = 1; i <= M; i ++) {
                int x = ey[i << 1 | 1], y = ey[i << 1];
                if (es[i] == '.' && vis[x] == vis_ && vis[y] != vis_) {
                    es[i] = '+';
                }
            }
        }
        void update_edge(int id) {
            if (es[id] == '+') {
                for (int j = 1; j <= M; j ++) {
                    if (es[j] == '+') {
                        es[j] = j < id ? 'y' : j == id ? 'n' : '.';
                    }
                }
            } else {
                for (int j = 1; j <= M; j ++) {
                    if (es[j] == '+') {
                        es[j] = 'y';
                    } else if (es[j] == '.') {
                        es[j] = j < id ? 'n' : j == id ? 'y' : '.';
                    }
                }
            }
        }
        void forward_flow(int i) {
            int x = ey[i << 1 | 1], y = ey[i << 1], c = ec[i << 1 | 1];
            if (es[i] == 'y') ans -= e[i][2];
            es[i] = 'n';
            ec[i << 1] = INF32 - c;
            ans += run_maxflow(S, T, INF32);
        }
        void backward_flow(int i) {
            int x = ey[i << 1 | 1], y = ey[i << 1], c = ec[i << 1 | 1];
            es[i] = 'y';
            ec[i << 1] = ec[i << 1 | 1] = 0;
            c -= run_maxflow(x, y, c);
            ans -= c;
            run_maxflow(x, S, c);
            run_maxflow(T, y, c);
            ans += e[i][2];
        }
        void expand(int my_id) {
            Graph tmp = *this;
            for (int i = 1; i <= M; i ++) {
                if (es[i] != '+') continue;
                forward_flow(i);
                if (ans < INF32) {
                    pq.push(HeapNode(ans, my_id, i));
                }
                backward_flow(i);
            }
            for (int i = 1; i <= M; i ++) {
                if (es[i] != '.') continue;
                backward_flow(i);
                if (ans < INF32) {
                    pq.push(HeapNode(ans, my_id, i));
                }
                forward_flow(i);
            }
            *this = tmp;
        }
    } g[MAX_G];

    void init_floyd() {
        int (*d)[MAX_N] = dis0;
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                d[i][j] = N;
            }
            d[i][i] = 0;
        }
        for (int i = 1; i <= M; i ++) {
            d[e[i][0]][e[i][1]] = 1;
            d[e[i][1]][e[i][0]] = 1;
        }
        for (int k = 1; k <= N; k ++) {
            for (int i = 1; i <= N; i ++) {
                for (int j = 1; j <= N; j ++) {
                    d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
                }
            }
        }
    }

    void main(int N_, int M_, int S_, int T_, int K, int e_[][3]) {
        N = N_, M = M_, S = S_, T = T_, e = e_;
        init_floyd();
        for (int i = 1, j = 2; i <= M; i ++) {
            int x = e[i][0], y = e[i][1];
            ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
            ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
            g[1].es[i] = '.';
        }
        for (int k = 1; k <= K; k ++) {
            if (k == 1) {
                g[1].es[0] = ' ';
                g[1].build_edge();
                g[1].ans += g[1].run_maxflow(S, T, INF32);
            } else if (pq.empty()) {
                printf("-1\n");
                break;
            } else {
                HeapNode p = pq.top();
                pq.pop();
                g[k] = g[p.from];
                g[k].update_edge(p.id);
                g[k].build_edge();
                g[k].ans += g[k].run_maxflow(S, T, INF32);
            }
            printf("%d\n", g[k].ans);
            g[k].get_cut_edge();
            g[k].expand(k);
        }
    }
}

int main() {
    static const int MAX_N = 150000 + 5;
    static int N, M, S, T, K, e[MAX_N << 1][3];
    N = read_int();
    M = read_int();
    S = read_int();
    T = read_int();
    K = read_int();
    int good_edge = 0;
    for (int i = 1; i <= M; i ++) {
        e[i][0] = read_int();
        e[i][1] = read_int();
        e[i][2] = read_int();
        good_edge += e[i][0] == S ^ e[i][1] == T;
    }
    if (M <= 20) {
        Subtask1::main(N, M, S, T, K, e);
    } else if (good_edge == M) {
        Subtask2::main(N, M, S, T, K, e);
    } else {
        Subtask3::main(N, M, S, T, K, e);
    }
    return 0;
}