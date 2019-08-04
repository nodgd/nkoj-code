#include <cstdio>

using namespace std;

const int MAX_N = 30 + 5;

int climb(int n) {
    static int f[MAX_N] = {1, 1, 2, 4};
    return f[n] ? f[n] : (f[n] = climb(n - 1) + climb(n - 2) + climb(n - 3) + climb(n - 4));
}

int main() {
    int n;
    scanf("%d", &n);
    printf("%d\n", climb(n));
    return 0;
}