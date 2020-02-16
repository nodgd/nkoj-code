#include <stdio.h>

using namespace std;

int main() {
    const int P = 1000000007;
    int N, M, ans;
    scanf("%d%d", &N, &M);
    ans = M;
    for (-- M; -- N; ans = 1ll * ans * M % P);
    printf("%d\n", ans);
    return 0;
}