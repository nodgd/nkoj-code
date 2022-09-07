#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 300 + 5;
const int MAX_V = 50000 + 5;
const int MAX_E = 500000 + 5;

mt19937 Rand(12345);
int R, C, X, Y, Z;
int a[MAX_N][MAX_N];
int V0, V1, E;
int elast[MAX_V], ey[MAX_E], enext[MAX_E];

void solve() {
    int k = X + Y + Z & 1 ? 1 : 2;
    for (int i = 1; i <= R; i ++) {
        for (int j = 1; j <= C; j ++) {
            a[i][j] = k;
            if (++ k > R * C) k = 1;
        }
    }

}

int main() {
    scanf("%d%d", &R, &C);
    scanf("%d%d%d", &X, &Y, &Z);
    while (!solve());
    for (int i = 1; i <= R; i ++) {
        for (int j = 1; j <= C; j ++) {
            printf("%d%c", a[i][j], j < C ? ' ' : '\n');
        }
    }
    return 0;
}