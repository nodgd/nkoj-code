#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int T, N, M;
char a[MAX_N];

int main() {
    scanf("%d", &T);
    while (T --) {
        scanf("%d%d", &N, &M);
        int ov = 0;
        a[N + 1] = a[0] = 0;
        for (int i = 1; i <= N || ov; i ++) {
            ov += (N + 1 - i) * M;
            a[N + 1 - i] = ov % 10 + '0';
            ov /= 10;
        }
        printf("%s\n", a[0] ? a : a + 1);
    }
    return 0;
}