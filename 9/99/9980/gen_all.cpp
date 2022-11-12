#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(0x99a);
char fn[1000];
typedef long long i64;

void gen(int sid, i64 N) {
    int pid = 0;
    for (i64 d = N; d >= 1; d /= 8) {
        for (i64 i = 1; i <= 3; i ++) {
            i64 l, r;
            do {
                r = Rand() % N + 1;
                l = r - Rand() % d;
                string sr = to_string(r);
                if (i == 1) {
                    if (sr.find("0") == -1) {
                        l = -1;
                    }
                } else {
                    if (sr.find("0") != -1) { 
                        l = -1;
                    }
                }
            } while (l < 1);
            sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
            FILE *f = fopen(fn, "w");
            fprintf(f, "%lld %lld\n", l, r);
            fclose(f);

            sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
            system(fn);
        }
    }
}

int main() {
    gen(1, 1e6);
    gen(2, 1e18);
    return 0;
}