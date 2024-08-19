#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;

int N;
int ex[MAX_N], ey[MAX_N], es[MAX_N], d[MAX_N];
bitset<1 << 28> vis;
#define pc __builtin_popcount

void dfs(int s) {
    vis.set(s);
    for (int x = 1; x <= N; x ++) {
        int e = es[x] & ~s;
        if (pc(e) < 3) continue;
        for (int i = 0; i < N; i ++) {
            if (~e >> i & 1) continue;
            for (int j = i + 1; j < N; j ++) {
                if (~e >> j & 1) continue;
                for (int k = j + 1; k < N; k ++) {
                    if (~e >> k & 1) continue;
                    int t = s ^ (1 << i) ^ (1 << j) ^ (1 << k);
                    if (!vis[t]) dfs(t);
                }
            }
        }
    }
}
int main() {
    scanf("%d", &N);
    assert(N <= 28);
    for (int i = 0; i < N; i ++) {
        scanf("%d%d", &ex[i], &ey[i]);
        es[ex[i]] |= 1 << i;
        es[ey[i]] |= 1 << i;
    }
    dfs(0);
    printf("%d\n", vis.count());
    return 0;
}