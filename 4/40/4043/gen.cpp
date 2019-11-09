#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    int N = 1000;
    printf("%d\n", N);
    for (int i = 1; i < N; i ++) {
        printf("%c", "<>"[rand() >> 5 & 1]);
    }
    return 0;
}