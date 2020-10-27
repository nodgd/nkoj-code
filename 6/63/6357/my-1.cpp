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

const int MAX_N = 1000000 + 5;

int N, elast[MAX_N];
struct Edge {
    int y, z, next;
} e[MAX_N << 1];
stack<int> st;
int dfn[MAX_N], dfn_;
int n, av[MAX_N << 1];
i64 ans, hei[MAX_N];
deque<int> q;
i64 az[MAX_N << 1], ah[MAX_N << 1];

void dfs_init(int u, int jfa) {
    st.push(jfa);
    dfn[u] = 1;
    for (int j = elast[u]; j; j = e[j].next) {
        if (j ^ jfa ^ 1) {
            int v = e[j].y;
            if (!dfn[v]) {
                fath[v] = u;
                dfs_init(v, j);
            } else {
                av[0] = v;
                Z += az[1] = e[j].z;
                for (int jj = 0; st.size() && e[jj].y != v; ) {
                    jj = st.top();
                    av[++ n] = e[jj].y;
                    dfn[av[n]] = -1;
                    az[n + 1] = e[jj].z;
                }
            }
        }
    }
}
void dp_init(int u, int fa) {
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y, z = e[j].z;
        if (v != fa && dfn[v] > 0) {
            dp_init(v, u);
            ans = max(ans, hei[u] + hei[v] + z);
            hei[u] = max(hei[u], hei[v] + z);
        }
    }
}

int main() {
    N = read_int();
    for (int i = 1, j = 2; i <= N; i ++) {
        int x = read_int();
        int y = read_int();
        int z = read_int();
        e[j].y = y;
        e[j].z = z;
        e[j].next = elast[x];
        elast[x] = j ++;
        e[j].y = y;
        e[j].z = z;
        e[j].next = elast[y];
        elast[y] = j ++;
    }
    dfs_init(1, 0);
    for (int i = 1; i <= n; i ++) {
        dp_init(av[i], 0);
        av[i + n] = av[i];
        ah[i + n] = ah[i] = hei[av[i]];
        az[i + n] = az[i];
    }
    for (int i = 1; i <= n + n; i ++) {
        az[i] += az[i - 1];
    }
    for (int i = 1; i <= n + n; i ++) {
        for (; q.size() && az[i] - az[q.front()] << 1 > az[n]; q.pop_front());
        if (q.size()) {
            ans = max(ans, ah[i] + az[i] + ah[q.front()] - az[q.front()]);
        }
        for (; q.size() && ah[q.back()] - az[q.back()] >= ah[i] - az[i]; q.pop_back());
        q.push_back(i);
    }
    printf("%lld\n", ans);
    return 0;
}