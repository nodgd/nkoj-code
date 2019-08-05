#include <cstdio>
#include <cmath>

using namespace std;

int T[10000];
bool have[10000];

int main() {
    int n = 200;
    T[1] = 0;
    T[2] = 1;
    for (int i = 3, j; i <= n; i ++) {
        T[i] = T[i / 2] + T[(i + 1) / 2] + 2;
        for (j = 1; j * 2 < i; j *= 2);
        T[i] = T[j] + T[i - j] + 2;
    }
    for (int i = 1; i <= n; i ++) {
        printf("%d %d %lf\n", i, T[i], ceil(1.5 * i) - 2 - T[i]);
    }
    return 0;
}