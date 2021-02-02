#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;

typedef bitset<MAX_N> Row;

int main() {
    for (int N = 1; N <= 100; N ++) {
        printf("N=%d\n", N);
        for (int i = 0; i < N; i ++) {
            vector<Row> a(N);
            a[0].set(i);
            for (int j = 1; j < N; j ++) {
                a[j] ^= a[j - 1] << 1 ^ a[j - 1] ^ a[j - 1] >> 1;
                a[j].reset(N);
                if (j + 1 < N) a[j + 1] ^= a[j - 1];
            }
            printf("i=%2d %s\n", i, a[N - 1].to_string().c_str() + MAX_N - N);
        }
        printf("\n");
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}