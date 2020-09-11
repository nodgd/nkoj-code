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

typedef pair<int,int> p32;

const int MAX_N = 200000 + 5;
const int MAX_M = 300000 + 5;
const int MAX_Q = 200000 + 5;

int N, M, Q, n;
struct Edge {
    int u, v;
} e[MAX_M];
int qn, q[MAX_Q][2], qans[MAX_Q];
int son[MAX_N][2], dfn[MAX_N][2], dfn_;
struct Query {
    int ux, v, k, ty;
} qk[MAX_Q << 1];
int bc[MAX_N];

void dfs(int u) {
    if (u <= N) {
        dfn[u][0] = dfn[u][1] = ++ dfn_;
    } else {
        dfn[u][0] = dfn_ + 1;
        dfs(son[u][0]);
        dfs(son[u][1]);
        dfn[u][1] = dfn_;
    }
}

int main() {
    N = read_int();
    M = read_int();
    Q = read_int();
    for (int i = 1; i <= M; i ++) {
        e[i].u = read_int();
        e[i].v = read_int();
    }
    n = N;
    for (int i = 1; i <= Q; i ++) {
        int k = read_int();
        int u = read_int();
        int v = read_int();
        if (k == 0) {
            assert(u != v);
            n ++;
            son[n][0] = u;
            son[n][1] = v;
        } else {
            qn ++;
            q[qn][0] = u;
            q[qn][1] = v;
        }
    }
    for (int i = n; i >= 1; i --) {
        if (!dfn[i][0]) {
            dfs(i);
        }
    }
    sort(e + 1, e + 1 + M, [&] (const Edge &a, const Edge &b) {
        return dfn[a.u][0] < dfn[b.u][0];
    });
    for (int i = 1, j = 1; i <= qn; i ++) {
        qk[j ++] = (Query) {dfn[q[i][0]][0] - 1, q[i][1], i, -1};
        qk[j ++] = (Query) {dfn[q[i][0]][1], q[i][1], i, 1};
    }
    sort(qk + 1, qk + 1 + qn + qn, [&] (const Query &a, const Query &b) {
        return a.ux < b.ux;
    });
    for (int i = 1, k = 1; i <= qn + qn; i ++) {
        for (; k <= M && dfn[e[k].u][0] <= qk[i].ux; k ++) {
            for (int j = dfn[e[k].v][0]; j <= N; j += j & -j) {
                bc[j] ++;
            }
        }
        int cnt = 0;
        for (int j = dfn[qk[i].v][1]; j >= 1; j -= j & -j) {
            cnt += bc[j];
        }
        for (int j = dfn[qk[i].v][0] - 1; j >= 1; j -= j & -j) {
            cnt -= bc[j];
        }
        qans[qk[i].k] += cnt * qk[i].ty;
    }
    for (int i = 1; i <= qn; i ++) {
        printf(qans[i] ? "Yes\n" : "No\n");
    }
    return 0;
}