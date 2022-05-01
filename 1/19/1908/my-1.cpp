#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int N, A;
pair<int,int> a[MAX_N];
int c[MAX_N], ans[MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d", &a[i].first, &a[i].second);
        a[i].first ++, a[i].second ++;
        A = max(A, a[i].second);
    }
    sort(a + 1, a + 1 + N);
    for (int i = 1; i <= N; i ++) {
        for (int j = a[i].second; j <= A; j += j & -j) {
            c[j] ++;
        }
        int t = 0;
        for (int j = a[i].second; j >= 1; j -= j & -j) {
            t += c[j];
        }
        ans[t] ++;
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d\n", ans[i]);
    }
    return 0;
}