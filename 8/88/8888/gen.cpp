#include <bits/stdc++.h>

using namespace std;

int main() {
    mt19937 rnd(time(0));
    freopen("1.in", "w", stdout);
    typedef unsigned int u32;
    u32 Q = 1e5;
    printf("%u\n", Q);
    for (int i = 1; i <= Q; i ++) {
        u32 n = rnd() | 1u;
        if (i == 1) n = 1u;
        if (i == 2) n = ~0u;
        // n &= 0x3fffffff;
        printf("%u\n", n);
    }
    return 0;
}