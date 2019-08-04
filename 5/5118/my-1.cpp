#include <cstdio>

using namespace std;

const int MAX_N = 20000 + 5;
const int P = 32767;

int p[MAX_N];

int pell(int n) {
    if (n <= 2) {
        return n;
    } else if (p[n] != -1) {
        return p[n];
    } else {
        return p[n] = (2 * pell(n - 1) + pell(n - 2)) % P;
    }
}

int main() {
    for (int i = 0; i < MAX_N; i ++) {
        p[i] = -1;
    }
    int T, n;
    scanf("%d", &T);
    for (int i = 1; i <= T; i ++) {
        scanf("%d", &n);
        printf("%d\n", pell(n));
    }
    return 0;
}