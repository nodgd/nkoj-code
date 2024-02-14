#include <bits/stdc++.h>

using namespace std;

int main() {
    int N = 50000;
    printf("%d\n", N);
    for (int i = 1; i <= N / 4; i ++) {
        printf("%d %d\n", i, i);
    }
    for (int i = 1; i <= N / 4; i ++) {
        printf("%d %d\n", -i, i);
    }
    for (int i = 1; i <= N / 4; i ++) {
        printf("%d %d\n", i, N - i);
    }
    for (int i = 1; i <= N / 4; i ++) {
        printf("%d %d\n", -i, N - i);
    }
    return 0;    
}