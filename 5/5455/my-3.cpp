#include <cstdio>

using namespace std;

const int MAX_N = 100000 + 5;

int N, M;
int a[MAX_N];

int main() {
    int sum = 0, ans = 0;
    scanf("%d%d", &N, &M);
    for (int i = 1, j = 0; i <= N; i ++) {
        scanf("%d", &a[i]);
        for (sum += a[i]; sum > M; sum -= a[j ++]);
        ans += sum == M;
    }
    printf("%d\n", ans);
    return 0;
}