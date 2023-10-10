#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;

int N, M, D, ans;
int ks[MAX_N], kc[MAX_N];
vector<int> ka[MAX_N];
int lnk[MAX_N], vis[MAX_N], vis_;

int hungary(int i) {
    for (int j: ka[i]) {
        if (vis[j] != vis_) {
            vis[j] = vis_;
            if (!lnk[j] || hungary(lnk[j])) {
                lnk[j] = i;
                return 1;
            }
        }
    }
    return 0;
}

int main() {
    scanf("%d%d%d", &N, &M, &D);
    for (int i = 1, k; i <= M; i ++) {
        scanf("%d%d%d", &kc[i], &ks[i], &k);
        for (int j; k --; ) {
            scanf("%d", &j);
            ka[i].push_back(j);
        }
    }
    for (int i = 1; i <= M; i ++) {
        vis_ ++;
        ans += hungary(i);
    }
    if (ans != N) {
        printf("ERROR ans=%d, N=%d\n", ans, N);
        exit(0);
    }
    return 0;
}