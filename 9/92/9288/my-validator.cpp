#include <bits/stdc++.h>

using namespace std;

int main() {
    int N, l, r, L = 1e7;
    assert(scanf("%d", &N) == 1);
    assert(1 <= N && N <= 1e6);
    for (int i = 1; i <= N; i ++) {
        assert(scanf("%d%d", &l, &r) == 2);
        assert(-L <= l && l <= r && r <= L);
    }
    return 0;
}