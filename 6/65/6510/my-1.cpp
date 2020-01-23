#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 2187 + 5;

char a[MAX_N][MAX_N];

void draw(int n, int x, int y) {
    if (n == 1) {
        a[x][y] = 'X';
    } else {
        int m = n / 3;
        draw(m, x, y);
        draw(m, x + m + m, y);
        draw(m, x, y + m + m);
        draw(m, x + m, y + m);
        draw(m, x + m + m, y + m + m);
    }
}

int main() {
    int n, N;
    scanf("%d", &n);
    for (N = 1; -- n; N *= 3);
    for (int x = 0; x < N; x ++) {
        memset(a[x], ' ', N);
    }
    draw(N, 0, 0);
    for (int x = 0; x < N; x ++) {
        printf("%s\n", a[x]);
    }
    return 0;
}