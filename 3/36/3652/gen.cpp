#include <bits/stdc++.h>

using namespace std;

mt19937 Rand;

int main() {
    if (1) {
        int x = 0;
        FILE *f = fopen("gen.in", "w");
        if (f) {
            fscanf(f, "%d", &x);
            fclose(f);
        }
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", x + 1);
        fclose(f);
        Rand.seed(x);
    }

    freopen("datax.in", "w", stdout);
    int N = 8;
    int X = (1ll << 3) - 1;
    printf("%d\n\n", N);
    vector<int> s;
    for (int i = 1; i <= N; i ++) {
        int x = 0;
        if (s.empty() || Rand() & 1) {
            do {
                x = Rand() & X;
            } while (!x);
            s.push_back(x);
        } else {
            int j = Rand() % s.size();
            x = -s[j];
            s[j] = s.back();
            s.pop_back();
        }
        printf("%d%c", x, i < N ? '\n' : '\n');
    }
    return 0;
}