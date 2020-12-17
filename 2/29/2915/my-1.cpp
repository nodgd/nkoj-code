#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100 + 5;
const int MAX_T = 500 + 5;

int N, T;
int f[MAX_T][MAX_T];
struct Section {
    int l, r, v;
    bool operator < (const Section &s) const {
        return l < s.l;
    }
} a[MAX_N];

int main() {
    scanf("%d%d", &T, &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d%d", &a[i].l, &a[i].r, &a[i].v);
    }
    sort(a + 1, a + 1 + N);
    for (int i = 1; i <= N; i ++) {
        int l = a[i].l, r = a[i].r, v = a[i].v;
        for (int x = T; x >= 0; x --) {
            for (int y = T; y >= 0; y --) {
                if (r <= x) {
                    f[x][y] = max(f[x][y], f[l - 1][y] + v);
                }
                if (r <= y) {
                    f[x][y] = max(f[x][y], f[x][l - 1] + v);
                }
            }
        }
    }
    printf("%d\n", f[T][T]);
    return 0;
}