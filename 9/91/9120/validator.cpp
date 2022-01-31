#include <bits/stdc++.h>

using namespace std;

char fn[10000];

int main() {
    for (int p = 1; p <= 14; p ++) {
        printf("p=%d\n", p);
        sprintf(fn, "%d.in", p);
        FILE *f = fopen(fn, "r");
        assert(f);
        int T, n, k, sn = 0;
        assert(fscanf(f, "%d", &T) == 1);
        assert(1 <= T && T <= 400);
        set<pair<int,int>> s;
        for (int i = 1; i <= T; i ++) {
            assert(fscanf(f, "%d%d", &n, &k) == 2);
            assert(4 <= n && n <= 1 << 16);
            assert(n == (n & -n));
            assert(0 <= k && k < n);
            assert(s.count(make_pair(n, k)) == 0);
            sn += n;
            s.insert(make_pair(n, k));
        }
        assert(sn <= 1 << 16);
        assert(fscanf(f, "%s", fn) == -1);
        fclose(f);
    }
    return 0; 
}