#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 10 + 5;
const int MAX_M = 20 + 5;
const int INF32 = 1e9;

int T, N, M;
struct Edge {
    int x, y, z;
} e[MAX_M];
int fath[MAX_N];
int ans, ans_s;

int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}

int main() {
    scanf("%d", &T);
    for (; T --; ) {
        scanf("%d%d", &N, &M);
        for (int i = 0; i < M; i ++) {
            scanf("%d%d%d", &e[i].x, &e[i].y, &e[i].z);
        }
        ans = INF32;
        for (int s = 0; s < 1 << M; s ++) {
            int res = 0, c = 1;
            for (int i = 0; i < M; i ++) {
                res += s >> i & 1 ? e[i].z : 0;
                c += s >> i & 1;
            }
            if (c < N) res = INF32;
            for (int k = 0; k < M && res < ans; k ++) {
                if (s >> k & 1) {
                    for (int i = 1; i <= N; i ++) fath[i] = i;
                    int c = 1;
                    for (int i = 0; i < M; i ++) {
                        if ((s >> i & 1) && i != k) {
                            int x = get_fath(e[i].x);
                            int y = get_fath(e[i].y);
                            c += x != y, fath[x] = y;
                        }
                    }
                    if (c < N) res = INF32;
                }
            }
            if (ans > res) ans = res, ans_s = s;
        }
        printf("%d\n", ans);
        printf("ans_s=%x\n", ans_s);
        for (int i = 0; i < M; i ++) {
            if (ans_s >> i & 1) {
                printf("    %d %d %d\n", e[i].x, e[i].y, e[i].z);
            }
        }
    }
    return 0;
}