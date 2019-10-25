#include <bits/stdc++.h>

using namespace std;

int main() {
    freopen("data2.in", "w", stdout);
    srand(time(0));
    
    int N = 100000;
    int Q = 100000;
    int M = 1000000000;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        if (i <= 10) {
            int a = i * 3 + rand() % 10;
            printf("%d %d\n", a, i * 3);
        } else if (i <= 20) {
            int a = i * 3 - rand() % 10;
            printf("%d %d\n", a, i * 3);
        } else {
            int a = (rand() << 15 | rand()) % M + 1;
            int b = 64 - 19 + (int)sqrt(rand() % 400);
            printf("%d %d\n", a, b);
        }
    }
    printf("%d\n", Q);
    static int m[100000 + 5];
    for (int i = 1; i <= Q; i ++) {
        int t;
        if (i <= 100) {
            t = rand() % 30;
        } else if (i <= 200) {
            t = M - rand() % 30;
        } else {
            t = (rand() << 15 | rand()) % (M + 1);
        }
        int j = (rand() << 15 | rand()) % i + 1;
        m[i] = m[j];
        m[j] = t;
    }
    for (int i = 1; i <= Q; i ++) {
        printf("%d%c", m[i], i < Q ? ' ' : '\n');
    }
    return 0;
}