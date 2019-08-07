#include <cstdio>
#include <cmath>

using namespace std;

int N;

bool check(int x) {
    return x * log10(x) >= N - 1;
}

int main() {
    scanf("%d", &N);
    int l = 1, r = N + 10;
    while (l < r) {
        int mid = 0ll + l + r >> 1;
        if (check(mid)) {
            r = mid;
        } else {
            l = mid + 1;
        }
    }
    printf("%d\n", l);
    return 0;
}