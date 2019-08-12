#include <cstdio>

using namespace std;

int main() {
    int N = 5000;
    int L = 30000;
    printf("%d\n%d\n", L, N);
    auto get_min = [&] (int a, int b) {
        return a < b ? a : b;
    };
    for (int i = 1; i <= N; i ++) {
        int x = i - 1;
        int y = L - N + i;
        int z = get_min(i * 2 - 1, (N - i + 1) * 2 - 1) + L - N * 2 - 1;
        printf("%d %d %d\n", x, y, z);
    }
    return 0;
}