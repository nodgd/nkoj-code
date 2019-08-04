#include <cstdio>

using namespace std;

int N;

bool is_prime(int x) {
    if (x < 2) {
        return false;
    }
    for (int i = 2; i * i <= x; i ++) {
        if (x % i == 0) {
            return false;
        }
    }
    return true;
}

void find(int k, int x) {
    if (k == N) {
        printf("%d\n", x);
    }
    static int y[4] = {1, 3, 7, 9};
    for (int i = 0; i < 4; i ++) {
        int xx = 10 * x + y[i];
        if (is_prime(xx)) {
            find(k + 1, xx);
        }
    }
}

int main() {
    scanf("%d", &N);
    find(1, 2);
    find(1, 3);
    find(1, 5);
    find(1, 7);
    return 0;
}