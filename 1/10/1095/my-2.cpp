#include <bits/stdc++.h>

using namespace std;

int N, M, color, ans;
int a[1000000 + 5], cnt[2000 + 5];

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    ans = 999999999;
    queue<int> q;
    for (int i = 1; i <= N; i ++) {
        q.push(a[i]);
        if (a[i] && ++ cnt[a[i]] == 1) {
            color ++;
        }
        while (q.size() && (q.front() == 0 || cnt[q.front()] > 1)) {
            cnt[q.front()] --;
            q.pop();
        }
        if (color == M && ans > q.size()) {
            ans = q.size();
        }
    }
    printf("%d\n", ans <= N ? ans : -1);
    return 0;
}