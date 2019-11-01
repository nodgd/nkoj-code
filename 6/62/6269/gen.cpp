#include <bits/stdc++.h>

using namespace std;

int a[200 + 5];
int b[200 + 5];

int main() {
    srand(time(0));
    int N = 200 - rand() % 80;
    int M = 200;
    for (int i = 1; i <= N; i ++) {
        b[i] = rand() % 100 + 101;
    }
    for (int i = 1; i <= N; i ++) {
        a[i] = sqrt(b[i]);
        for (; a[i] > 0 && rand() % 4 != 0; a[i] --);
        b[i] = rand() % (200 - a[i] * a[i] + 1) + a[i] * a[i];
        for (; b[i] > 0 && rand() % 10 != 0; b[i] --);
    }
    for (int i = N + 1; i <= M; i ++) {
        b[i] = rand() % 201;
    }
    for (int i = 1; i <= N; i ++) {
        int j = rand() % i + 1;
        swap(a[i], a[j]);
    }
    for (int i = 1; i <= M; i ++) {
        int j = rand() % i + 1;
        swap(b[i], b[j]);
    }
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        printf("%d%c", b[i], i < M ? ' ' : '\n');
    }
    return 0;
}