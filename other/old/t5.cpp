#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 64;

int n, m;
int a[MAX_N], b[MAX_N];
unsigned long long S, T;
bool win;

int main() {
    scanf("%d%d", &n, &m);
    for (int i = 0; i < n; i ++) {
        scanf("%d%d", &a[i], &b[i]);
    }
    for (int i = 0; i < n; ++ i) {
        for (int j = i + 1; j < n; ++ j) {
            if (a[i] > a[j]) {
                swap(a[i], a[j]);
                swap(b[i], b[j]);
            }
        }
    }
    S = 0;
    T = 0;
    for (int i = 1, j = 0; i <= m; i ++) {
        while (j < n && a[j] <= i) {
            T |= 1ull << (b[j] - 1);
            ++ j;
        }
        win = ~S & T;
        S = S << 1 ^ win;
    }
    puts(win ? "Win" : "Loss");
    printf("%x\n", S);
    return 0;
}