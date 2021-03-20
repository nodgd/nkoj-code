#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    freopen("data/data7.in", "w", stdout);
    int T = 40;
    static int n[45];
    printf("%d\n", T);
    long long sn = 0;
    for (int i = 1; i <= T; i ++) {
        n[i] = rand() << 15 | rand();
        sn += n[i];
    }
    for (int i = 1; i <= T; i ++) {
        n[i] = 30000ll * n[i] / sn;
        n[i] = min(max(n[i], 1), 5000);
        int k = (rand() << 15 | rand()) % (int)pow(n[i], 1) + 1;
        k = rand() % 3 + 1;
        printf("%d %d\n", n[i], k);
    }
    return 0;
}