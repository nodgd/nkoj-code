#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200 + 5;

int N, A;
int x[MAX_N], y[MAX_N], r[MAX_N];

int main() {
    freopen("np.in", "r", stdin);
    freopen("np.out", "w", stdout);
    scanf("%d%d", &N, &A);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d", &x[i], &y[i]);
        r[i] = i;
    }
    sort(x + 1, x + 1 + N);
    sort(y + 1, y + 1 + N);
    set<int> ans;
    for (int i = 1; i <= N; i ++) {
        if (x[i] == A) {
            ans.insert(y[i]);
            ans.insert(y[N + 1 - i]);
        }
    }
    for (set<int>::iterator it = ans.begin(); it != ans.end(); it ++) {
        printf("%d\n", *it);
    }
    return 0;
}