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

const int MAX_N = 200000 + 5;
const int INF32 = 1.01e9;

int N, M;
int ans[MAX_N], deg[MAX_N], elast[MAX_N];
struct Edge {
    int x, y, a, b, next;
} e[MAX_N];
queue<int> q;
set<pair<int,int>> qe[MAX_N], qg;

int main() {
    N = read_int(), M = read_int();
    for (int j = 1; j <= M; j ++) {
        e[j].x = read_int();
        e[j].y = read_int();
        e[j].a = read_int();
        e[j].b = read_int();
        e[j].next = elast[e[j].y];
        elast[e[j].y] = j;
        deg[e[j].x] ++;
    }
    for (int x = 1; x <= N; x ++) {
        if (!deg[x]) {
            q.push(x);
        }
    }
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int j = elast[u], v; j; j = e[j].next) {
            if (!-- deg[v = e[j].x]) {
                q.push(v);
            }
        }
    }
    for (int j = 1; j <= M; j ++) {
        if (deg[e[j].y]) {
            qe[e[j].x].insert(make_pair(e[j].a, j));
        }
    }
    for (int x = 1; x <= N; x ++) {
        ans[x] = INF32;
        if (!qe[x].empty()) {
            qg.insert(*qe[x].begin());
        }
    }
    while (!qg.empty()) {
        pair<int,int> t = *-- qg.end();
        qg.erase(t);
        int i = t.second, y = e[i].x;
        ans[y] = e[i].a;
        for (int j = elast[y]; j; j = e[j].next) {
            if (e[j].a < ans[y] - e[j].b) {
                int x = e[j].x;
                qg.erase(*qe[x].begin());
                qe[x].erase(make_pair(e[j].a, j));
                e[j].a = ans[y] - e[j].b;
                qe[x].insert(make_pair(e[j].a, j));
                qg.insert(*qe[x].begin());
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", ans[i] < INF32 ? ans[i] : -1, i < N ? '\n' : '\n');
    }
    return 0;
}