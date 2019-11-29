#include <bits/stdc++.h>

using namespace std;

typedef unsigned long long u64;

int main() {
    int N;
    u64 K;
    scanf("%llu%llu", &N, &K);
    for (int i = N - 1, d = 0; i >= 0; i --) {
        if (K & 1ull << i) {
            K = ~K;
            printf("1");
        } else {
            printf("0");
        }
    }
    printf("\n");
    return 0;
}