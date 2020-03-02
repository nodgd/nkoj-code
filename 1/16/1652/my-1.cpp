#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 5000 + 5;

int N, T, x, y;
char a[MAX_N];

inline void move(char c) {
    x += c == 'E' ? 1 : c == 'W' ? -1 : 0;
    y += c == 'N' ? 1 : c == 'S' ? -1 : 0;
}

int main() {
    scanf("%s%d", a, &T);
    N = strlen(a);
    x = y = 0;
    for (int i = 0; i < N; i ++) {
        move(a[i]);
    }
    x *= T / N;
    y *= T / N;
    T %= N;
    for (int i = 0; i < T; i ++) {
        move(a[i]);
    }
    printf("%d %d\n", x, y);
    return 0;
}