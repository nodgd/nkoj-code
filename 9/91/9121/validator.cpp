#include <bits/stdc++.h>

using namespace std;

char fn[100];
const int MAX_N = 200000 + 5;
int T, N, K, a[MAX_N];

int main() {
    for (int pid = 1; pid <= 20; pid ++) {
        sprintf(fn, "data/%d.in", pid);
        FILE *f = fopen(fn, "r");
        assert(fscanf(f, "%d", &T) == 1);
        assert(1 <= T && T <= 30000);
        int Nsum = 0;
        for (int t = 1; t <= T; t ++) {
            assert(fscanf(f, "%d%d", &N, &K) == 2);
            assert(1 <= K && K <= N && N <= 200000);
            Nsum += N;
            assert(Nsum <= 200000);
            for (int i = 1; i <= N; i ++) {
                assert(fscanf(f, "%d", &a[i]) == 1);
                assert(1 <= a[i] && a[i] <= N);
            }
        }
        printf("%s ok\n", fn);
    }
    return 0;
}