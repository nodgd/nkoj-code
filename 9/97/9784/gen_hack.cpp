#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(9784);

const int MAX_N = 200000 + 5;

int N;
int fath[MAX_N];

int main() {
    N = 200000;
    printf("%d\n", N);
    for (int i = 2; i <= N; i ++) {
        if (i > N * 0.5) {
            fath[i] = i < N ? i + 1 : 1;
        } else {
            do {
                fath[i] = Rand() % N + 1;
            } while (fath[i] <= i);
        }
        printf("%d%c", fath[i], i < N ? ' ' : '\n');
    }
    return 0;
}