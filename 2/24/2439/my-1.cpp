#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 16 + 5;
const int MAX_M = 120 + 5;
const int MAX_2N = 1 << 16 | 5;
const int INF32 = 999999999;

int N, M;
int a[MAX_N];
struct Edge {
    int x, y, z;
    bool operator < (const Edge &b) const {
        return z < b.z;
    }
};
Edge e[MAX_M];
int fath[MAX_N];
int sa[MAX_2N], f[MAX_2N];

int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}

int get_mst(int S) {
    int c = 0;
    for (int i = 0; i < N; i ++) {
        fath[i] = i;
        c += S >> i & 1;
    }
    int res = 0;
    for (int i = 1; i <= M && c > 1; i ++) {
        int x = e[i].x;
        int y = e[i].y;
        if (S >> x & 1 && S >> y & 1) {
            x = get_fath(x);
            y = get_fath(y);
            if (x != y) {
                fath[x] = y;
                c --;
                res += e[i].z;
            }
        }
    }
    return c == 1 ? res : INF32;
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 0; i < N; i ++) {
        scanf("%d", &a[i]);
    }
    for (int i = 1; i <= M; i ++) {
        scanf("%d%d%d", &e[i].x, &e[i].y, &e[i].z);
    }
    sort(e + 1, e + 1 + M);
    for (int S = 1; S < 1 << N; S ++) {
        f[S] = INF32;
        for (int i = 0; i < N; i ++) {
            if (S >> i & 1) {
                sa[S] = sa[S ^ 1 << i] + a[i];
                break;
            }
        }
        if (sa[S] == 0) {
            f[S] = get_mst(S);
            for (int T = S - 1 & S; T > S - T; T = T - 1 & S) {
                if (sa[T] == 0 && f[S] > f[T] + f[S ^ T]) {
                    f[S] = f[T] + f[S ^ T];
                }
            }
        }
    }
    int ans = f[(1 << N) - 1];
    if (ans == INF32) {
        printf("Impossible\n");
    } else {
        printf("%d\n", ans);
    }
    return 0;
}