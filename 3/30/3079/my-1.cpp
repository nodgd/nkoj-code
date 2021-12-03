#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;

int M, B, D;
int N, deg[MAX_N], vis[MAX_N], fath[MAX_N], sd[MAX_N];

int get_fath(int x) {
    return fath[x] ? fath[x] = get_fath(fath[x]) : x;
}
int main() {
    scanf("%d", &M);
    for (int i = 1; i <= M; i ++) {
        int x, y;
        scanf("%d%d", &x, &y);
        deg[x] ++, deg[y] --;
        vis[x] = vis[y] = 1;
        N = max(max(N, x), y);
        x = get_fath(x), y = get_fath(y);
        if (x != y) fath[x] = y;
    }
    for (int i = 1; i <= N; i ++) {
        if (deg[i] > 0) {
            int x = get_fath(i);
            sd[x] += deg[i];
        }
    }
    vector<int> bd;
    for (int i = 1; i <= N; i ++) {
        if (vis[i] && !fath[i]) {
            bd.push_back(sd[i]);
        }
    }
    sort(bd.begin(), bd.end(), greater<int>());
    for (int i = 1; i < (int)bd.size(); i ++) {
        bd[0] += max(bd[i] - 1, 0), M ++;
    }
    M += max(bd[0] - 1, 0);
    printf("%d\n", M + 1);
    return 0;
}