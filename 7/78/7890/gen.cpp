#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    int A = rand() % 1000 + 1;
    int B = rand() % 1000 + 1;
    int X = 1e9;

    freopen("data/data10.in", "w", stdout);
    int N = 200000;
    A = B = 1;

    static int a[200005];
    set<int> s;
    for (int i = 1; i <= N; i ++) {
        do {
            a[i] = (rand() << 15 | rand()) % X + 1;
        } while (s.count(a[i]));
        s.insert(a[i]);
    }
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    printf("%d %d\n", A, B);
    return 0;
}