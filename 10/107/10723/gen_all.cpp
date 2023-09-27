#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(0xcf186400 + 'h');
int pid;
char fn[1000];

void gen_one(string Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int T = 100;
    long long N_ = 1e18;
    fprintf(f, "%d\n", T);
    for (int i = 1; i <= T; i ++) {
        long long N = Rand() % N_ + 1;
        if (Ty == "small") N = i;
        if (Ty == "corner") {
            N = (1ll << (i + 1 >> 1)) - (i & 1);
        }
        fprintf(f, "%lld\n", N);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one("small");
    gen_one("rand");
    gen_one("corner");
    return 0;
}