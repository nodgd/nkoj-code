#include <bits/stdc++.h>

using namespace std;

const int P = 19491001;
int Q, T, f[P + 5];

int main() {
    f[0] = 0, f[1] = 1;
    for (int i = 2; i < P; i ++) {
        f[i] = f[i - 1] + f[i - 2] + 1;
        f[i] -= f[i] >= P ? P : 0;
    }
    scanf("%d", &Q);
    for (long long N; Q --; ) {
        scanf("%lld", &N);
        printf("%d\n", f[N % (P - 1)]);
    }
    return 0;
}