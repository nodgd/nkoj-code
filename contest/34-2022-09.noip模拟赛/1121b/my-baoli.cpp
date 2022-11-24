#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 2000 + 5;

int N, V, K;
int al[MAX_N], ar[MAX_N], ac[MAX_N], af[MAX_N];
vector<int> ans, now;

void dfs(int x) {
    // if (1) {
    //     printf("x=%d, now=", x);
    //     for (int y: now) printf("%d,", y);
    //     printf("\n");
    // }
    int ok = 1;
    for (int i = 1; i <= N; i ++) {
        ok &= af[i] > 0;
    }
    if (ok) {
        ans = now;
        return;
    }
    if (ok = ac[x] > 0) {
        for (int i = 1; i <= N; i ++) {
            if (al[i] <= x && x < ar[i]) {
                ok &= af[i] < K;
            }
        }
    }
    if (ok) {
        for (int i = 1; i <= N; i ++) {
            af[i] += al[i] <= x && x < ar[i];
        }
        now.push_back(x);
        dfs(x + 1);
        now.pop_back();
        for (int i = 1; i <= N; i ++) {
            af[i] -= al[i] <= x && x < ar[i];
        }
    }
    if (ans.size()) return;
    ok = 1;
    for (int i = 1; i <= N; i ++) {
        if (ar[i] == x + 1 && af[i] == 0) {
            ok = 0;
        }
    }
    if (ok) {
        dfs(x + 1);
    }
}
int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d", &al[i], &ar[i]);
        V = max(V, ++ ar[i]);
        ac[al[i]] ++, ac[ar[i]] --;
    }
    assert(V <= 21);
    for (int i = 1; i <= V; i ++) {
        ac[i] += ac[i - 1];
        // printf("i=%d, ac=%d\n", i, ac[i]);
    }
    for (K = 1; ; K ++) {
        dfs(1);
        if (ans.size()) break;
    }
    printf("%d\n", K);
    for (int i = 0; i < (int)ans.size(); i ++) {
        printf("%d%c", ans[i], i + 1 < (int)ans.size() ? ' ' : '\n');
    }
    return 0;
}