#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 50 + 5;

int N, sum, a[MAX_N], b[MAX_N];
vector<vector<int>> ans;

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]), sum += a[i];
    }
    if ((N & 1) && sum % N || (~N & 1) && sum % (N >> 1)) {
        return printf("No\n"), 0;
    }
    if ((~N & 1) && sum / (N >> 1) & 1) {
        for (int i = 1; i <= N; i ++) {
            a[i] += b[i] = i;
        }
        ans.push_back(vector<int>(b + 1, b + 1 + N));
    }
    while (1) {
        // for (int i = 1; i <= N; i ++) {
        //     printf("%d%c", a[i], i < N ? ',' : '\n');
        // }
        int mx = 1, mn = 1;
        for (int i = 1; i <= N; i ++) {
            mx = a[mx] < a[i] ? i : mx;
            mn = a[mn] > a[i] ? i : mn;
        }
        if (a[mx] == a[mn]) break;
        // printf("mx=%d, mn=%d\n", mx, mn);
        for (int i = 1, j = 3; i <= N; i ++) {
            b[i] = i == mx ? 1 : i == mn ? 2 : j ++;
            a[i] += b[i];
        }
        ans.push_back(vector<int>(b + 1, b + 1 + N));
        for (int i = 1, j = N - 2; i <= N; i ++) {
            b[i] = i == mx ? N - 1 : i == mn ? N : j --;
            a[i] += b[i];
        }
        ans.push_back(vector<int>(b + 1, b + 1 + N));
        
    }
    printf("Yes\n%d\n", (int)ans.size());
    for (auto &c: ans) {
        for (int i = 0; i < N; i ++) {
            printf("%d%c", c[i], i + 1 < N ? ' ' : '\n');
        }
    }
    return 0;
}