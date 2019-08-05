#include <cstdio>

using namespace std;

const int MAX_N = 100000 + 5;

int N, M;
int a[MAX_N];

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    int sum = 0, ans = 0;
    for (int i = 1, j = 0; i <= N; i ++) {
        sum += a[i];
        while (sum > M) {
            sum -= a[j];
            j ++;
        }
        if (sum == M) {
            ans ++;
        }
    }
    printf("%d\n", ans);
    return 0;
}