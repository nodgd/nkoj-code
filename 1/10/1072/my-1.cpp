#include <cstdio>
#include <algorithm>

using namespace std;

const int MAX_N = 20 + 5;

int n;
int a[MAX_N];
int sa[MAX_N];
int ans;

void dfs(int i, int s1, int s2) {
    if (s1 < s2) {
        swap(s1, s2);
    }
    if (i == 0) {
        if (ans > s1 - s2) {
            ans = s1 - s2;
        }
        return;
    }
    if (s2 + sa[i] + ans < s1) {
        return;
    }
    dfs(i - 1, s1, s2 + a[i]);
    dfs(i - 1, s1 + a[i], s2);
}

int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; i ++) {
        scanf("%d", a + i);
    }
    sort(a + 1, a + n + 1);
    sa[0] = 0;
    for (int i = 1; i <= n; i ++) {
        sa[i] = sa[i - 1] + a[i];
    }
    ans = sa[n];
    dfs(n, 0, 0);
    printf("%d\n", ans);
    return 0;
}