#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int N, M, V, Tp;
struct Player {
    int w, l, r;
    bool operator < (const Player &t) const {
        return l < t.l || l == t.l && r < t.r;
    }
} p[MAX_N];

int main() {
    assert(scanf("%d", &N) == 1);
    assert(1 <= N && N <= 200000);
    assert(scanf("%d", &M) == 1);
    assert(1 <= M && M <= 200000);
    assert(scanf("%d", &V) == 1);
    assert(0 <= V && V <= 1e9);
    assert(scanf("%d", &Tp) == 1);
    assert(0 <= Tp && Tp <= 1);
    for (int i = 1; i <= N; i ++) {
        assert(scanf("%d", &p[i].w) == 1);
        assert(0 <= p[i].w && p[i].w <= 1e9);
        assert(scanf("%d", &p[i].l) == 1);
        assert(scanf("%d", &p[i].r) == 1);
        // printf("i=%d\n", i);
        assert(1 <= p[i].l && p[i].l <= p[i].r && p[i].r <= M);
    }
    sort(p + 1, p + 1 + N);
    for (int i = 2; i <= N; i ++) {
        assert(p[i - 1].r <= p[i].r);
    }
    return 0;
}