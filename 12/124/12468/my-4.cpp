#include <bits/stdc++.h>

using namespace std;

typedef vector<int> v32;

int T, N;
map<int,int> ans[10];
int get_hash(const v32 &a) {
    int h = 0;
    for (int i = 1; i < N; i ++) {
        h = h << 6 | a[i];
    }
    return h;
}
int dfs(v32 &a) {
    int a0 = a[0];
    if (a0) for (int &x: a) x -= a0;
    int ah = get_hash(a);
    if (ah == 0) return a0;
    if (ans[N].count(ah)) return ans[N][ah] + a0;
    int res = 1e9;
    for (int i = 0; i < N; i ++) {
        for (int j = i + 1; j < N; j ++) {
            if (a[i] == a[j]) continue;
            v32 b = a;
            b[i] = a[i] + a[j] >> 1;
            b[j] = b[i];
            sort(b.begin(), b.end());
            res = min(res, dfs(b));
        }
    }
    ans[N][ah] = res;
    return res + a0;
}

int main() {
    for (scanf("%d", &T); T --; ) {
        scanf("%d", &N);
        v32 a(N, 0);
        for (int &x: a) scanf("%d", &x);
        sort(a.begin(), a.end());
        if (N > 6) a.resize(N = 6);
        int res = dfs(a);
        printf("%d\n", res);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}