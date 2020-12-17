#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    int cnt = 0, cnt2 = 0;
    for (int T = 1; T <= 25; T ++) {
        static char fn[100];
        sprintf(fn, "data/%02d.in", T);
        FILE *f = fopen(fn, "r");
        int N, M, a, b, c, d = -1, s = 0;
        fscanf(f, "%d%d", &N, &M);
        cnt += M <= 22;
        for (int i = 1; i <= M; i ++) {
            fscanf(f, "%d%d%d", &a, &b, &c);
            if (a == 1 && b == N || a == N && b == 1) {
                d = c;
            } else {
                s += c;
            }
        }
        cnt2 += M > 22 && d > s;
        printf("T=%3d, N=%3d, M=%3d, d=%10d, s=%10d\n", T, N, M, d, s);
    }
    printf("cnt=%d, cnt2=%d\n", cnt, cnt2);
    return 0;
}