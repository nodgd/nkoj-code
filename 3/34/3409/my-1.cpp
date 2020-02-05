#include <stdio.h>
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

const int MAX_N = 100000 + 5;
const int P = 1000000007;

int N, M;
int ey[MAX_N << 1], ez[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int group[MAX_N], ans;

void add_edge(int x, int y, int z, int &j) {
    ey[j] = y;
    ez[j] = z;
    enext[j] = elast[x];
    elast[x] = j ++;
}

void dfs(int u, int gr) {
    group[u] = gr;
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j], w = ez[j];
        if (!group[v]) {
            dfs(v, gr ^ w);
        } else if (gr ^ w ^ group[v]) {
            ans = 0;
        }
    }
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1, j = 1; i <= M; i ++) {
        int x = read_int();
        int y = read_int();
        int z = read_int();
        add_edge(x, y, !z, j);
        add_edge(y, x, !z, j);
    }
    ans = P + 1 >> 1;
    for (int i = 1; i <= N; i ++) {
        if (!group[i]) {
            ans += ans;
            ans -= ans >= P ? P : 0;
            dfs(i, 2);
            if (ans == 0) {
                break;
            }
        }
    }
    printf("%d\n", ans);
    return 0;
}