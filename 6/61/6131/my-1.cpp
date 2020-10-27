#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 6000 + 5;
const int P = 1000000007;

int N;
struct Node {
    int x, y;
    bool operator < (const Node &p) const {
        return x < p.x;
    }
} a[MAX_N];
int f[MAX_N][2], ans;

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d", &a[i].x, &a[i].y);
    }
    sort(a + 1, a + 1 + N);
    for (int i = 1; i <= N; i ++) {
        f[i][0] = f[i][1] = 1;
        for (int j = i - 1; j >= 1; j --) {
            if (a[j].y < a[i].y) {
                f[i][0] += f[j][1], f[i][0] -= f[i][0] >= P ? P : 0;
            } else {
                f[j][1] += f[i][0], f[j][1] -= f[j][1] >= P ? P : 0;
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        ans += f[i][0], ans -= ans >= P ? P : 0;
        ans += f[i][1], ans -= ans >= P ? P : 0;
    }
    ans -= N, ans += ans < 0 ? P : 0;
    printf("%d\n", ans);
    return 0;
}