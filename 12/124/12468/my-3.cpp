#include <bits/stdc++.h>

using namespace std;

typedef vector<int> v32;

int T, N;
vector<v32> arr[10];
vector<int> ans[10];

bool operator < (const v32 &a, const v32 &b) {
    for (int i = 0; i < (int)a.size(); i ++) {
        if (a[i] != b[i]) {
            return a[i] < b[i];
        }
    }
    return 0;
}

void dfs_all(int i, v32 &a) {
    if (i == N) {
        arr[N].push_back(a);
        return;
    }
    for (a[i] = a[i - 1]; a[i] <= 50; a[i] ++) {
        dfs_all(i + 1, a);
    }
}
void solve(int k) {
    v32 a = arr[N][k], b;
    if (a[N - 1] == 0) {
        ans[N][k] = 0;
        return;
    }
    for (int i = 0; i + 1 < N; i ++) {
        if (a[i] == a[i + 1]) continue;
        b = a;
        b[i] = a[i] + a[i + 1] >> 1;
        b[i + 1] = b[i];
        int b0 = b[0];
        for (int &x: b) x -= b0;
        int j = lower_bound(arr[N].begin(), arr[N].end(), b) - arr[N].begin();
        if (ans[N][j] == 1e9) solve(j);
        ans[N][k] = min(ans[N][k], ans[N][j] + b0);
    }
}

int main() {
    for (N = 2; N <= 6; N ++) {
        v32 a(N, 0);
        dfs_all(1, a);
        int M = arr[N].size();
        ans[N].resize(M, 1e9);
        for (int i = 0; i < M; i ++) {
            solve(i);
        }
    }
    fprintf(stderr, "clock=%d\n", clock());

    int T, N;
    for (scanf("%d", &T); T --; ) {
        scanf("%d", &N);
        v32 a(N, 0);
        for (int &x: a) scanf("%d", &x);
        sort(a.begin(), a.end());
        int a0 = a[0];
        for (int &x: a) x -= a0;
        if (N > 6) a.resize(6), N = 6;
        int j = lower_bound(arr[N].begin(), arr[N].end(), a) - arr[N].begin();
        a0 += ans[N][j];
        printf("%d\n", a0);
    }
    return 0;
}