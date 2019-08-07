#include <cstdio>
#include <utility>
#include <algorithm>

const int MAX_N = 50000 + 5;
const int MAX_E = 10 + 5;

int N, K;
std::pair < int, int > a[MAX_N];
int e[MAX_E];

int main() {
    scanf("%d%d", &N, &K);
    for (int i = 1; i <= 10; i ++) {
        scanf("%d", &e[i]);
    }
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i].first);
    }
    for (int i = 1; i <= N; i ++) {
        a[i].first = - a[i].first;
        a[i].second = i;
    }
    std::sort(a + 1, a + 1 + N);
    for (int i = 1; i <= N; i ++) {
        a[i].first = - a[i].first;
        a[i].first = a[i].first + e[(i - 1) % 10 + 1];
        a[i].first = - a[i].first;
    }
    std::sort(a + 1, a + 1 + N);
    for (int i = 1; i <= K && i <= N; i ++) {
        printf("%d", a[i].second);
        if (i < K && i < N) {
            printf(" ");
        }
    }
    printf("\n");
    return 0;
}