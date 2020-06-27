#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;

int A, B;
char a[MAX_N], b[MAX_N];

int main() {
    srand(time(0));
    for (int i = 0; i < 1e9; i += rand());
    freopen("data/data10.in", "w", stdout);
    A = 500000;
    B = 100000;
    for (int i = 1; i <= B; i ++) {
        b[i] = '0' + i % 2;
    }
    for (int i = 1; i <= A; i ++) {
        a[i] = '0' + (rand() % 7 <= 5);
    }
    printf("%s\n%s\n", a + 1, b + 1);
    return 0;
}