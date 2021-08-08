#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int MAX_M = 200000 + 5;

int N, M;
char ch;
int a, x, y;
long long e[MAX_M];

void check(int f) {
    if (!f) {
        printf("invalid\n");
        exit(-1);
    }
}

int main() {
    freopen("cancer.in", "r", stdin);
    freopen("cancer.out", "w", stdout);
    check(scanf("%d", &N) == 1 && 1 <= N && N <= 100000);
    check(scanf("%d", &M) == 1 && 1 <= M && M <= 200000);
    for (int i = 1; i <= N; i ++) {
        check(scanf("%d", &a) == 1 && 1 <= a && a <= 1000000000);
    }
    for (int i = 1; i <= M; i ++) {
        check(scanf("%d", &x) == 1 && 1 <= x && x <= N);
        check(scanf("%d", &y) == 1 && 1 <= y && y <= N);
        check(x != y);
    }
    return 0;
}