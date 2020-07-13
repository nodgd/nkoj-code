#include <bits/stdc++.h>

using namespace std;

int N, M, e[30], u, U;
int bc[1 << 13 | 5];
int ans_s, ans_ec;

inline int popcount(int x)  {
    return bc[x & U] + bc[x >> u];
}

void dfs(int i, int s, int t, int c, int ec) {
    if (i == N) {
        if (c == u && ans_ec > ec) {
            ans_ec = ec;
            ans_s = s;
        }
        return;
    }
    if (ec >= ans_ec) {
        return;
    }
    if (c < u) {
        dfs(i + 1, s | 1 << i, t, c + 1, ec + popcount(e[i] & t));
    }
    if (c + N - i - 1 >= u) {
        dfs(i + 1, s, t | 1 << i, c, ec + popcount(e[i] & s));
    }
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= M; i ++) {
        int x, y;
        scanf("%d%d", &x, &y);
        x --, y --;
        assert(x != y && (~e[x] >> y & 1));
        e[x] |= 1 << y;
        e[y] |= 1 << x;
    }
    u = N >> 1, U = (1 << u) - 1;
    for (int i = 1; i <= U; i ++) {
        bc[i] = bc[i >> 1] + (i & 1);
    }
    ans_ec = M + 1;
    dfs(0, 0, 0, 0, 0);
    for (int i = 0; i < N; i ++) {
        if (ans_s >> i & 1) {
            printf("%d ", i + 1);
        }
    }
    printf("\n");
    return 0;
}