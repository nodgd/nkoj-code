#include <bits/stdc++.h>

using namespace std;

int p[50005];

int main() {
    srand(time(0));
    freopen("data/data10.in", "w", stdout);
    int N = 50000;
    int Q = 50000;
    int A = 10000;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        // j = i;
        p[i] = p[j];
        p[j] = i;
    }
    for (int i = 2; i <= N; i ++) {
        int j = i >> 1;
        if (i > N * 0.25) j = i - 1;
        if (i > N * 0.50) j = rand() % 3 + 1;
        if (i > N * 0.75) j = (rand() << 15 | rand()) % (i - 1) + 1;
        j = min(max(j, 1), i - 1);
        // j = i >> 1;
        printf("%d %d\n", p[i] - 1, p[j] - 1);
    }
    for (int i = 1; i <= N; i ++) {
        int a = 2520;
        for (int j = 1; j <= 2; j ++) {
            int t = rand() % 10 + 1;
            if (a * t <= A) a *= t;
            else if (a % t == 0 && rand() % 1000 == 0) a /= t;
        }
        printf("%d%c", a, i < N ? ' ' : '\n');
    }
    printf("%d\n", Q);
    for (int i = 1; i <= Q; i ++) {
        int u = (rand() << 15 | rand()) % N + 1;
        int v = (rand() << 15 | rand()) % N + 1;
        if (rand() % 8 == 0) {
            u = p[rand() % 3 + 1];
        }
        int a = 2520;
        for (int j = 1; j <= 2; j ++) {
            int t = rand() % 10 + 1;
            if (a * t <= A) a *= t;
            else if (a % t == 0 && rand() % 1000 == 0) a /= t;
        }
        if (rand() % 2)  {
            printf("F %d %d\n", u - 1, v - 1);
        } else {
            printf("C %d %d %d\n", u - 1, v - 1, a);
        }
    }
    return 0;
}