#include <cstdio>

using namespace std;

const int MAX_N = 2000 + 5;
const int P = 1000007;

int N, M;
int f[MAX_N];

int main() {
    scanf("%d%d", &N, &M);
    f[0] = 1;
    for (int i = 1; i <= M; i ++) {
        for (int j = i; j <= N; j ++) {
            f[j] += f[j - i];
            f[j] -= f[j] >= P ? P : 0;
        }
    }
    printf("%d\n", f[N]);
    return 0;
}