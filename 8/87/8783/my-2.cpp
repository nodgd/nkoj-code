#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 20000 + 5;

int N, M, V;
char a[MAX_N], b[MAX_N];
bitset<16384> f[MAX_N];  // 40MB

int val(int l, int r) {
    int v = 0;
    for (int i = 0; i <= r - l; i ++) {
        v += (a[r - i] == '1') * ((1 << i) - 1);
    }
    return v;
}

int main() {
    scanf("%s", a + 1);
    N = strlen(a + 1);
    for (int i = 1; i <= N; i ++) {
        M += a[i] == '1';
    }
    if (M == 0) {
        printf("No\n");
        return 0;
    }
    f[N + 1][0] = 1;
    for (int i = N; i >= 1; i --) {
        for (int c = 1; c <= 4 && c <= N - i + 1; c ++) {
            int v = val(i, i + c - 1);
            f[i] |= f[i + c] << v;
        }
    }

    for (V = 1; V < M; V <<= 1);
    for (; !f[1][V - M]; V <<= 1);
    for (int i = 1, j = V - M; i <= N;) {
        b[i] = '+';
        for (int c = 1; c <= 4; c ++) {
            int v = val(i, i + c - 1);
            if (j >= v && f[i + c][j - v]) {
                i += c, j -= v;
                break;
            }
        }
    }
    b[1] = 0;
    for (int i = 1; i <= N; i ++) {
        if (b[i]) printf("+");
        printf("%c", a[i]);
    }
    printf("\n");
    return 0;
}