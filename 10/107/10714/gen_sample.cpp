#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x107B);
char fn[1000];

const int MAX_N = 500000 + 5;

void gen_one(string fp, int N, int M) {
    sprintf(fn, "%s.in", fp.c_str());
    FILE *f = fopen(fn, "w");

    static int c[MAX_N], a[MAX_N];
    for (int i = 1; i <= N; i ++) c[i] = 1;
    for (int i = 1; i <= M - N; i ++) {
        int j = Rand() % N + 1;
        for (; j > 1 && Rand() % 3 == 0; j >>= 1);
        c[j] ++;
    }
    shuffle(c + 1, c + 1 + N, Rand);
    for (int i = 1; i <= N; i ++) c[i] += c[i - 1];

    int A = 1e9;
    set<int> sa;
    for (int i = 1; i <= M; i ++) {
        do {
            a[i] = Rand() % A + 1;
        } while (sa.count(a[i]));
        sa.insert(a[i]);
    }
    if (fp.back() == '5') {
        int l = M / 2 - Rand() % (M / 10);
        int r = M / 2 + Rand() % (M / 10);
        nth_element(a + 1, a + l, a + 1 + M);
        nth_element(a + 1, a + r, a + 1 + M);
        sort(a + l, a + r + 1);
    }

    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d\n", c[i] - c[i - 1]);
        for (int j = c[i - 1] + 1; j <= c[i]; j ++) {
            fprintf(f, "%d%c", a[j], j < c[i] ? ' ' : '\n');
        }
    }
    fclose(f);

    sprintf(fn, "std.exe < %s.in > %s.ans", fp.c_str(), fp.c_str());
    system(fn);
}

int main() {
    gen_one("marketeers3", 2000, 5000);
    gen_one("marketeers4", 5000, 500000);
    gen_one("marketeers5", 100000, 500000);
    return 0;
}