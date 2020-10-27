#include <bits/stdc++.h>

using namespace std;

const int MAX_M = 100 + 5;
const int MAX_2N = 1 << 24 | 5;

int N, M, N2, c[MAX_M];
int a[MAX_2N];
struct Pair {
    int x, y;
    inline Pair push(int ai) {
        return ai <= y ? (Pair) {x, y - ai} : ai <= c[x] ? (Pair) {x + 1, c[x] - ai} : (Pair) {999, 0};
    }
    inline void update(const Pair &p) {
        if (x > p.x || x == p.x && y < p.y) {
            x = p.x, y = p.y;
        }
    }
} f[MAX_2N];

int main() {
    scanf("%d%d", &N, &M);
    N2 = 1 << N;
    for (int i = 0; i < N; i ++) {
        scanf("%d", &a[i]);
    }
    for (int i = 0; i < M; i ++) {
        scanf("%d", &c[i]);
    }
    sort(a, a + N, greater<int>());
    sort(c, c + M, greater<int>());
    for (int i = N - 1; i >= 0; i --) {
        a[1 << i] = a[i], a[i] = 0;
    }
    f[0] = (Pair) {0, 0};
    for (int s = 1; s < N2; s ++) {
        register Pair tmp = (Pair) {999, 0};
        for (register int ss = s, t; t = ss & -ss; ss ^= t) {
            tmp.update(f[s ^ t].push(a[t]));
        }
        f[s] = tmp;
    }
    if (f[N2 - 1].x <= N) {
        printf("%d\n", f[N2 - 1].x);
    } else {
        printf("NIE\n");
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}