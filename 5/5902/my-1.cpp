#include <cstdio>

using namespace std;

const int MAX_N = 100000 + 5;
const int P = 1000000007;

int N;
int f[MAX_N];

int main() {
    N = 100000;
    f[0] = 1;
    for (int i = 1; i <= N; i ++) {
        for (int j = i; j <= N; j ++) {
            f[j] += f[j - i];
            f[j] -= f[j] >= P ? P : 0;
        }
    }
    freopen("table.txt", "w", stdout);
    for (int i = 0; i <= N; i ++) {
        printf("%d %d\n", i, f[i]);
    }
    return 0;
}