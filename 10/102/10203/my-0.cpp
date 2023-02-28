#include <bits/stdc++.h>

using namespace std;

char buf[1 << 20];
void quitf(const char* rep) {
    printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 100000 + 5;
int N, a[MAX_N << 1];

int main() {
    if (scanf("%d", &N) != 1 ||
        N < 1 || N > 1e5) {
        quitf("N error");
    }
    for (int i = 1; i <= N * 2 - 2; i ++) {
        if (scanf("%d", &a[i]) != 1 ||
            a[i] < 1 || a[i] > N - 1) {
            quitf("a[i] error");
        }
    }
    if (scanf("%s", buf) != -1) {
        quitf("extra input");
    }
    quitf("ok");
    return 0;
}