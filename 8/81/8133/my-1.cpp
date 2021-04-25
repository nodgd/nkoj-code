#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int N;
char a[MAX_N], b[MAX_N], c[MAX_N];
int f[MAX_N][2];

inline void umin(int &x, int y) {
    x = x > y ? y : x;
}
int main() {
    scanf("%d%s%s%s", &N, a + 1, b + 1, c + 1);
    f[N + 1][0] = 0;
    f[N + 1][1] = 1e9;
    for (int i = N; i >= 1; i --) {
        int t = (a[i] - '0') + (b[i] - '0') - (c[i] - '0');
        f[i][0] = f[i + 1][0] + 1;
        f[i][1] = f[i + 1][1] + 1;
        if (t == 0) umin(f[i][0], f[i + 1][0]);
        if (t == -1) umin(f[i][0], f[i + 1][1]);
        if (t == 10) umin(f[i][1], f[i + 1][0]);
        if (t == 9) umin(f[i][1], f[i + 1][1]);
    }
    printf("%d\n", f[1][0]);
    return 0;
}