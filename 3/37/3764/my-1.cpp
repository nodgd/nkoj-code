#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 50000 + 5;

int N;
int fath[MAX_N], dis[MAX_N];

int get_fath(int u) {
    if (fath[u] != u) {
        int fa = fath[u];
        fath[u] = get_fath(fath[u]);
        dis[u] += dis[fa];
    }
    return fath[u];
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
    }
    for (int op, x, y; scanf("%d%d", &op, &x) == 2; ) {
        if (op == 1) {
            scanf("%d", &y);
            fath[x] = y;
            dis[x] = abs(x - y) % 1000;
        } else {
            y = get_fath(x);
            printf("%d\n", dis[x]);
        }
    }
    return 0;
}