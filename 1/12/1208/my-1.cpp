#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 350 + 5;

int N, M;
int fath[MAX_N], dis[MAX_N];

int get_fath(int x) {
    if (fath[x] != x) {
        int y = get_fath(fath[x]);
        dis[x] += dis[fath[x]];
        fath[x] = y;
    }
    return fath[x];
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        fath[i] = i, dis[i] = 0;
    }
    for (int i = 1; i <= M; i ++) {
        int x, y, z;
        scanf("%d%d%d", &x, &y, &z);
        int fx = get_fath(x);
        int fy = get_fath(y);
        if (fx != fy) {
            if (dis[x] + z - dis[y] > 0) {
                fath[fy] = fx;
                dis[fy] = dis[x] + z - dis[y];
            } else {
                fath[fx] = fy;
                dis[fx] = dis[y] - z - dis[x];
            }
        } else if (dis[y] - dis[x] != z) {
            printf("-1\n");
            return 0;
        }
    }
    for (int i = 1; i <= N; i ++) {
        get_fath(i);
        printf("%d\n", dis[i]);
    }
    return 0;
}