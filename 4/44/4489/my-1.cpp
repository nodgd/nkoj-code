#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;

typedef bitset<MAX_N> Bits;

int N, M, ans;
Bits e[MAX_N], e_[MAX_N];

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1, x, y; i <= M; i ++) {
        scanf("%d%d", &x, &y);
        if (x > y) swap(x, y);
        e[x].set(y);
    }
    for (int x = 1; x <= N; x ++) {
        for (int y = x + 1; y <= N; y ++) {
            if (!e[x][y]) e_[x].set(y);
        }
    }
    for (int x = 1; x <= N; x ++) {
        for (int y = x + 1; y <= N; y ++) {
            if (e[x][y]) {
                ans += (e[x] & e[y]).count();
            } else {
                ans += (e_[x] & e_[y]).count();
            }
        }
    }
    printf("%d\n", ans);
    return 0;
}