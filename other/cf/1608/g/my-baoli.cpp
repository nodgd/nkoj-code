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
inline int read_string(char* s) {
    char* s0 = s;
    for (char ch = read_char(); ch > ' '; ch = read_char()) {
        *s ++ = ch;
    }
    return s - s0;
}

const int MAX_N = 100000 + 5;
const int MAX_L = 600000 + 5;

int N, M, Q;
char buf[MAX_N];
int elast[MAX_N], ey[MAX_N << 1], ez[MAX_N << 1], enext[MAX_N << 1];
int fath[MAX_N], dep[MAX_N], chf[MAX_N];
string sq[MAX_N];

void dfs_init(int u, int fa) {
    fath[u] = fa, dep[u] = dep[fa] + 1;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            chf[v] = ez[j];
            dfs_init(v, u);
        }
    }
}

int main() {
    N = read_int(), M = read_int(), Q = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int(), y = read_int(), z;
        read_string(buf), z = buf[0];
        ey[j] = y, ez[j] = z, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, ez[j] = z, enext[j] = elast[y], elast[y] = j ++;
    }
    dfs_init(1, 0);
    for (int i = 1; i <= M; i ++) {
        int len = read_string(buf);
        buf[len] = 0, sq[i] = buf;
    }
    for (; Q --; ) {
        int u = read_int(), v = read_int();
        string st, st_;
        while (u != v) {
            if (dep[u] < dep[v]) {
                st_.push_back(chf[v]);
                v = fath[v];
            } else if (dep[u] > dep[v]) {
                st.push_back(chf[u]);
                u = fath[u];
            } else {
                st_.push_back(chf[v]);
                v = fath[v];
                st.push_back(chf[u]);
                u = fath[u];
            }
        }
        st.insert(st.end(), st_.rbegin(), st_.rend());
        int kl = read_int(), kr = read_int(), res = 0;
        for (int k = kl; k <= kr; k ++) {
            int m = (int)sq[k].size() - (int)st.size();
            for (int i = 0; i <= m; i ++) {
                res += st == sq[k].substr(i, st.size());
            }
        }
        printf("%d\n", res);
    }
    return 0;
}