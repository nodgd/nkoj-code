#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, M1, M2;
pair<int,int> a[MAX_N << 1];
int b[MAX_N], f1[MAX_N], f2[MAX_N], ans;

void solve(int M, int f[]) {
    for (int i = 1, ta, tb; i <= M; i ++) {
        scanf("%d%d", &ta, &tb);
        a[i * 2 - 1] = make_pair(ta, i);
        a[i * 2] = make_pair(tb, -i);
    }
    sort(a + 1, a + 1 + M * 2);
    priority_queue<int> pq;
    for (int i = 1; i <= M; i ++) {
        pq.push(-i);
    }
    for (int i = 1; i <= M * 2; i ++) {
        if (a[i].second > 0) {
            b[a[i].second] = pq.top();
            f[-pq.top()] ++;
            pq.pop();
        } else {
            pq.push(b[-a[i].second]);
        }
    }
    for (int i = 1; i <= N; i ++) {
        f[i] += f[i - 1];
    }
}

int main() {
    scanf("%d%d%d", &N, &M1, &M2);
    solve(M1, f1);
    solve(M2, f2);
    for (int i = 0; i <= N; i ++) {
        ans = max(ans, f1[i] + f2[N - i]);
    }
    printf("%d\n", ans);
}