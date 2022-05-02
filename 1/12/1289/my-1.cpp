#include <bits/stdc++.h>

using namespace std;

char buf[100];

int main() {
    int N, l, c;
    scanf("%d", &N);
    for (l = 1, c = 9; ; l ++, c *= 10) {
        if (N <= l * c) break;
        N -= l * c;
    }
    int x = 1;
    for (int i = 1; i < l; i ++) x *= 10;
    x += (N - 1) / l;
    N = (N - 1) % l;
    sprintf(buf, "%d", x);
    printf("%c\n", buf[N]);
    return 0;
}