#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x107C);
char fn[1000];

const int MAX_N = 1000000 + 5;

void gen_one(string fp, int N, int C) {
    sprintf(fn, "%s.in", fp.c_str());
    FILE *f = fopen(fn, "w");

    static pair<int,int> a[MAX_N];

    int L = 1e9;
    for (int i = 1; i <= N; i ++) {
        int x, y;
        do {
            x = Rand() % L + 1;
            if (Rand() % 2 == 1) {
                y = Rand() % L + 1;
            } else {
                y = x + 1 + Rand() % (L / 10000);
            }
        } while (x == y || y > L);
        if (Rand() & 1) swap(x, y);
        a[i] = make_pair(x, y);
    }

    if (fp.back() == '6') {
        int x0 = Rand() % (L / 10) + 1;
        for (int i = 1; i <= N; i ++) {
            int x, y;
            if (i <= N * 0.25) {
                x = 1 + Rand() % (L / 10);
                y = L - Rand() % (L / 10);
                if (Rand() & 1) swap(x, y);
            } else if (i <= N * 0.5) {
                do {
                    x = x0, y = x0 + 1;
                    for (; Rand() % 3 != 0; x ++, y ++);
                    for (; Rand() % 3 != 0; x --, y --);
                } while (x < 1 || y > L);
            }
            if (Rand() % 2) swap(x, y);
            a[i] = make_pair(x, y);
        }
    }
    shuffle(a + 1, a + 1 + N, Rand);

    fprintf(f, "%d %d\n", N, C);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d %d\n", a[i].first, a[i].second);
    }
    fclose(f);

    sprintf(fn, "std.exe < %s.in > %s.ans", fp.c_str(), fp.c_str());
    system(fn);
}

int main() {
    gen_one("voyage4", 1e5, 0);
    gen_one("voyage5", 1e5, 1);
    gen_one("voyage6", 1e5, 1e9);
    gen_one("voyage7", 1e5, 2333);
    return 0;
}