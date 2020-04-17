#include <bits/stdc++.h>

using namespace std;

const int P = 10000;
const int MAX_T = 15000 + 5;

int N, T, f[MAX_T];

int main() {
    f[0] = 0;
    f[1] = 1;
    for (int i = 2; ; i ++) {
        f[i] = (f[i - 1] + f[i - 2]) % P;
        if (f[i] == 1 && f[i - 1] == 0) {
            T = i - 1;
            break;
        }
    }
    while (scanf("%d", &N) == 1 && N >= 0) {
        printf("%d\n", f[N % T]);
    }
    return 0;
}