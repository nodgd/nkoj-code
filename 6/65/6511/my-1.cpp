#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1 << 10 | 5;

char a[MAX_N][MAX_N << 1];

void draw(int n, int x, int y) {
    if (n == 2) {
        a[x][y + 1] = '/';
        a[x][y + 2] = '\\';
        a[x + 1][y] = '/';
        a[x + 1][y + 1] = '_';
        a[x + 1][y + 2] = '_';
        a[x + 1][y + 3] = '\\';
    } else {
        int m = n >> 1;
        draw(m, x, y + m);
        draw(m, x + m, y);
        draw(m, x + m, y + n);
    }
}

int main() {
    int n, N;
    scanf("%d", &n);
    N = 1 << n;
    for (int x = 0; x < N; x ++) {
        memset(a[x], ' ', N + N);
    }
    draw(N, 0, 0);
    for (int x = 0; x < N; x ++) {
        puts(a[x]);
    }
    return 0;
}