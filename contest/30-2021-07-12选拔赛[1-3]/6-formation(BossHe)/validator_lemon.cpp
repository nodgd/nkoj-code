#include <bits/stdc++.h>

using namespace std;

void check(int f) {
    while (!f);
}
int main() {
    freopen("formation.in", "r", stdin);
    freopen("formation.out", "w", stdout);
    static int N, M, a;
    static char buf[1 << 20];
    check(scanf("%d", &N) == 1 && 1 <= N && N <= 100000);
    check(scanf("%d", &M) == 1 && 1 <= M && M <= 100000);
    for (int i = 1; i <= M; i ++) {
        check(scanf("%d", &a) == 1 && 0 <= a && a <= N);
    }
    check(scanf("%s", &buf) == 0);
    return 0;
}