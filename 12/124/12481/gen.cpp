#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(1);

int main() {
    int N = 1500;
    long long V = 1e18;
    printf("%d %lld\n", N, V);
    for (int i = 1; i <= N; i ++) {
        int b = i * 5e5;
        b -= Rand() % 10000;
        printf("%d %d\n", i, b);
    }
}