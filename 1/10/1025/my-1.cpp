#include <cstdio>
#include <algorithm>

const int MAX_M = 50 + 5;
const int MAX_S = 200 + 5;
const int MAX_C = 200 + 5;

int M, S, C;
int a[MAX_C];
int ad[MAX_C];


int main() {
    scanf("%d%d%d", &M, &S, &C);
    for (int i = 1; i <= C; i ++) {
        scanf("%d", &a[i]);
    }
    std::sort(a + 1, a + 1 + C);
    for (int i = 1 ;i < C; i ++) {
        ad[i] = a[i + 1] - a[i];
    }
    std::sort(ad + 1, ad + C);
    int ans = 0;
    for (int i = 1; i <= C - M; i ++) {
        ans += ad[i];
    }
    if (M <= C) {
        ans += M;
    } else {
        ans += C;
    }
    printf("%d\n", ans);
    return 0;
}