#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 2000 + 5;
const int MAX_S = 2000000 + 5;

int N, S, a;
bitset<MAX_S> f;

int main() {
    scanf("%d", &N);
    f[0] = 1;
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a);
        S += a;
        f |= f << a;
    }
    for (a = S >> 1; !f[a]; a --);
    printf("%d\n", S - a);
    return 0;
}