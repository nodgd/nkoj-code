#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 2000 + 5;
const int MAX_M = 200000 + 5;

int T, N, M;
int ans1, ans2;
char is_prime[MAX_M];
struct Point {
    int x, y;
} p[MAX_N];
inline int dis(const Point &a, const Point &b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

int main() {
    M = 2e5;
    for (int i = 2; i <= M; i ++) {
        is_prime[i] = 1;
    }
    for (int i = 2; i <= M; i ++) {
        if (is_prime[i]) {
            for (int j = i << 1; j <= M; j += i) {
                is_prime[j] = 0;
            }
        }
    }
    for (scanf("%d", &T); T --; ) {
        scanf("%d%d", &N, &M);
        for (int i = 1; i <= N; i ++) {
            scanf("%d%d", &p[i].x, &p[i].y);
        }
        ans1 = ans2 = 0;
        for (int i = 1; i <= N; i ++) {
            for (int j = i + 1; j <= N; j ++) {
                if (dis(p[i], p[j]) == 2) {
                    for (int k = 1; k <= N; k ++) {
                        if (k != i && k != j) {
                            int d1 = dis(p[i], p[k]), d2 = dis(p[j], p[k]);
                            if (is_prime[d1] && is_prime[d2]) {
                                ans1 ++;
                                if (d1 == 2 && d2 == 2) {
                                    ans2 ++;
                                }
                            }
                        }
                    }
                }
            }
        }
        ans1 -= ans2 / 3 * 2;
        printf("%d\n", ans1);
    }
    return 0;
}