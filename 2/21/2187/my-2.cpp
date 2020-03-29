#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int P = 365 * 24 * 60 * 60;

int N;
struct Item {
    int a, b;
} c[MAX_N];

bool operator < (Item x, Item y) {
    return x.a * y.b < x.b * y.a;
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d", &c[i].a, &c[i].b);
    }
    sort(c + 1, c + 1 + N);
    long long ans = 0;
    for (int i = 1; i <= N; i ++) {
        ans += c[i].a + ans * c[i].b;
        ans %= P;
    }
    printf("%lld\n", ans);
    return 0;
}