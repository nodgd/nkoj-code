#include <cstdio>
#include <deque>

using namespace std;

const int MAX_N = 200000 + 5;

int N;
int a[MAX_N];
int al[MAX_N], ar[MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    deque<int> q;
    q.push_back(0);
    for (int i = 1; i <= N; i ++) {
        while (!q.empty() && a[q.back()] > a[i]) {
            ar[q.back()] = i;
            q.pop_back();
        }
        al[i] = q.back();
        q.push_back(i);
    }
    while (!q.empty()) {
        ar[q.back()] = N + 1;
        q.pop_back();
    }
    long long ans = 0;
    for (int i = 1; i <= N; i ++) {
        ans += 1ll * a[i] * (ar[i] - i) * (i - al[i]);
    }
    printf("%lld\n", ans);
    return 0;
}