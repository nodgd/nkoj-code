#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 50 + 5;
typedef vector<int> v32;

int T, N;
bool operator < (const v32 &a, const v32 &b) {
    for (int i = 0; i < N; i ++) {
        if (a[i] != b[i]) {
            return a[i] > b[i];
        }
    }
    return 0;
}

int main() {
    for (scanf("%d", &T); T --;) {
        scanf("%d", &N);
        v32 a(N, 0);
        for (int &x: a) scanf("%d", &x);
        sort(a.begin(), a.end(), greater<int>());
        int ans = a[0];

        priority_queue<v32> pq;
        set<v32> vis;
        pq.push(a);
        while (pq.size()) {
            a = pq.top();
            pq.pop();
            for (int i = 0; i + 1 < N; i ++) {
                if (a[i] != a[i + 1]) {
                    v32 b = a;
                    b[i] = a[i] + a[i + 1] >> 1;
                    b[i + 1] = b[i];
                    if (ans > b[0]) {
                        ans = b[0];
                        fprintf(stderr, "ans=%d\n", ans);
                    }
                    if (!vis.count(b)) {
                        vis.insert(b);
                        pq.push(b);
                    }
                }
            }
        }
        printf("%d\n", ans);
    }
    return 0;
}