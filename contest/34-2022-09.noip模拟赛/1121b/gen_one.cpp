#include <bits/stdc++.h>

using namespace std;

mt19937 Rand;

int main() {
    if (1) {
        int x = 0;
        FILE *f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &x);
            fclose(f);
        }
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", x + 1);
        fclose(f);
        Rand.seed(x);
    }

    int N = 20;
    int V = 20;
    printf("%d\n", N);
    set<pair<int,int>> s;
    for (int i = 1; i <= N; i ++) {
        int l, r;
        do {
            l = Rand() % V + 1;
            r = Rand() % V + 1;
            if (l > r) swap(l, r);
        } while (s.count(make_pair(l, r)));
        printf("%d %d\n", l, r);
        s.insert(make_pair(l, r));
    }
    return 0;
}