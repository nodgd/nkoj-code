#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int N, ans;
struct Card {
    int a, b;
    bool operator < (const Card &t) const {
        return a < t.a;
    }
} p[MAX_N];


int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d", &p[i].a, &p[i].b);
    }
    sort(p + 1, p + 1 + N);
    for (int i = 2; i <= N; i ++) {
        printf("i=%d, a=%d,b=%d\n", i, p[i].a, p[i].b);
        if (p[1].b < p[i].b) {
            swap(p[i].a, p[i].b);
            ans ++;
        }
    }
    sort(p + 1, p + 1 + N);
    for (int i = 2; i <= N; i ++) {
        if (p[i - 1].b < p[i].b) {
            printf("-1\n");
            return 0;
        }
    }
    ans = min(ans, N - ans);
    printf("%d\n", ans);
    return 0;
}