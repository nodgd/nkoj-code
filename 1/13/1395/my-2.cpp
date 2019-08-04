#include <cstdio>

using namespace std;

const int MAX_N = 200 + 5;
const int P = 504;

int N, K;
int f[MAX_N];

int main() {
    scanf("%d%d", &N, &K);
    f[0] = 1;
    for (int i = 1; i <= N * 2 - 1; i ++) {
        int c = i - (i % 2 == 0);
        for (int j = c < K ? c : K; j >= 1; j --) {
            f[j] = (f[j - 1] * (c - j + 1) + f[j]) % P;
        }
    }
    printf("%d\n", K <= N * 2 - 1 ? f[K] : 0);
    return 0;
}