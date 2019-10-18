#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 123;

int N, M, K;
int m[MAX_N], c[MAX_N], sum_c;
long long ans;
vector<int> a;

void dfs(int l, int r, int mx) {
    if (sum_c == 0) {
        ans ++;
        // printf("%d: ", ans);
        // for (int i = 0; i < N * K; i ++) {
        //     printf("%d ", a[i]);
        // }
        // printf("\n");
        return;
    }
    for (int i = 0; i < N; i ++) {
        if (c[i] == 0) continue;
        if (i < mx || (i == mx && l > r)) {
            a.push_back(m[i]);
            c[i] --;
            sum_c --;
            dfs(l + (i == mx), r, mx);
            a.back() = -m[i];
            dfs(l, r + (i == mx), mx);
            c[i] ++;
            sum_c ++;
            a.pop_back();
        } else {
            a.push_back(m[i]);
            c[i] --;
            sum_c --;
            dfs(i == mx ? l + 1 : 1, i == mx ? r : 0, i);
            c[i] ++;
            sum_c ++;
            a.pop_back();
        }
    }
}

int main() {
    scanf("%d%d%d", &N, &M, &K);
    m[0] = 1;
    for (int i = 1; i < N; i ++) {
        m[i] = m[i - 1] * M;
    }
    for (int i = 0; i < N; i ++) {
        c[i] = K;
    }
    sum_c = N * K;
    ans = 0;
    dfs(0, 0, -1);
    printf("%lld\n", ans);
    return 0;
}