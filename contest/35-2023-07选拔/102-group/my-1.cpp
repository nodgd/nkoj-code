#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;
const int MAX_M = 10000 + 5;

int N, M;
int elast[MAX_N], ey[MAX_M], enext[MAX_M];
int q[MAX_N], qh, qt, fath[MAX_N];
bitset<MAX_N> gr[MAX_N];

void write_line(const bitset<MAX_N> &g) {
    static char s[MAX_N];
    for (int i = 1; i <= N; i ++) {
        s[i] = g[i] + '0';
    }
    s[N + 1] = 0;
    puts(s + 1);
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1, j = 2; i <= M; i ++) {
        int x, y;
        scanf("%d%d", &x, &y);
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    fath[1] = 1;
    q[qh = 1] = 1, qt = 2;
    while (qh != qt) {
        int u = q[qh ++];
        for (int j = elast[u], v; j; j = enext[j]) {
            if (!fath[v = ey[j]]) {
                fath[v] = u;
                q[qt ++] = v;
            }
        }
    }
    for (int i = N; i >= 1; i --) {
        int v = q[i];
        gr[v][v] = 1;
        gr[fath[v]] |= gr[v];
    }
    for (int i = 1; i <= M; i ++) {
        int x = ey[i << 1 | 1], y = ey[i << 1];
        if (fath[x] == y) swap(x, y);
        if (x == fath[y]) {
            write_line(gr[y]);
        } else {
            write_line(gr[x] | gr[y]);
        }
    }
    return 0;
}