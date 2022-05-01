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

char wb[BUFFER_SIZE], *wp = wb;
inline void write_flush() {
    fwrite(wb, 1, wp - wb, stdout);
    wp = wb;
}
inline void write_char(char c) {
    *wp ++ = c;
    if (wp == wb + BUFFER_SIZE) {
        write_flush();
    }
}
inline void write_int(int x) {
    if (x == 0) {
        write_char('0');
    } else if (x < 0) {
        write_char('-');
        x = -x;
    }
    static char b[32], i;
    for (i = 1; x; i ++) {
        b[i] = x % 10 + '0';
        x /= 10;
    }
    for (i --; i; i --) {
        write_char(b[i]);
    }
}
inline void write_string(const char* s) {
    for (; *s; write_char(*s ++));
}

const int MAX_N = 500000 + 5;

int N, M;
int elast[MAX_N];
struct Edge {
    int y, z, next;
} e[MAX_N << 1];
int vis[MAX_N], siz[MAX_N], G;
vector<pair<int,int>> son;
vector<int> va, vb;
vector<pair<int,int>> opt;

void dfs1(int u) {
    vis[u] = 1;
    for (int j = elast[u], v; j; j = e[j].next) {
        if (!vis[v = e[j].y]) {
            e[j].z = e[j ^ 1].z = 1;
            dfs1(v);
        }
    }
}
void dfs2(int u) {
    int ms = 0;
    vis[u] = 2, siz[u] = 1;
    for (int j = elast[u], v; j; j = e[j].next) {
        if (vis[v = e[j].y] == 1) {
            dfs2(v);
            siz[u] += siz[v];
            ms = max(ms, siz[v]);
        }
    }
    ms = max(ms, N - siz[u]);
    if (ms << 1 <= N) G = u;
}
void dfs3(int u, int fa, vector<int> &ver)  {
    ver.push_back(u);
    for (int j = elast[u], v; j; j = e[j].next) {
        if ((v = e[j].y) != fa) {
            dfs3(v, u, ver);
            ver.push_back(u);
        }
    }
}
int main() {
    N = read_int(), M = read_int();
    for (int i = 1, j = 2; i <= M; i ++) {
        int x = read_int(), y = read_int();
        e[j].y = y, e[j].next = elast[x], elast[x] = j ++;
        e[j].y = x, e[j].next = elast[y], elast[y] = j ++;
    }
    dfs1(1);
    for (int i = 1; i <= N; i ++) {
        elast[i] = 0;
    }
    for (int j = 2; j <= M * 2 + 1; j ++) {
        if (e[j].z) {
            int x = e[j ^ 1].y;
            e[j].next = elast[x];
            elast[x] = j;
        }
    }
    dfs2(1);

    for (int j = elast[G]; j; j = e[j].next) {
        int v = e[j].y, s = siz[v] < siz[G] ? siz[v] : N - siz[G];
        son.push_back(make_pair(s, v));
    }
    sort(son.begin(), son.end());
    int Na = 0, Nb = 0;
    for (int i = (int)son.size() - 1; i >= 0; i --) {
        if (Na <= Nb) {
            dfs3(son[i].second, G, va);
            va.push_back(G);
            Na += son[i].first;
        } else {
            dfs3(son[i].second, G, vb);
            vb.push_back(G);
            Nb += son[i].first;
        }
    }

    vis[G] = 3;
    int I = 1, J = 2, na = (int)va.size(), nb = (int)vb.size();;
    for (int i = 0, j = 0; i < na || j < nb; i ++, j ++) {
        for (; i < na; i ++) {
            opt.push_back(make_pair(I, va[i]));
            if (vis[va[i]] <= 2) break;
        }
        for (; j < nb; j ++) {
            opt.push_back(make_pair(J, vb[j]));
            if (vis[vb[j]] <= 2) break;
        }
        int x = i < na ? va[i] : G;
        int y = j < nb ? vb[j] : G;
        vis[x] = vis[y] = 3;
        if (x != y) {
            opt.push_back(make_pair(0, 0));
            swap(I, J);
        }
    }

    write_int(G), write_char(' ');
    write_int((int)opt.size()), write_char('\n');
    for (pair<int,int> op: opt) {
        if (op.first == 1) {
            write_string("Ran "), write_int(op.second);
        } else if (op.first == 2) {
            write_string("Chen "), write_int(op.second);
        } else {
            write_string("Swap");
        }
        write_char('\n');
    }
    write_flush();
    return 0;
}