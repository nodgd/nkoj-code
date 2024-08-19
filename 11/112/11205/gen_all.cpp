#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11205);
int pid;
char fn[1000];

const int MAX_N = 5000000 + 5;
char s[MAX_N];

void gen_one(int T, int N, string Ty = "") {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        int n = N;
        if (N >= 300 && tid != 1) n -= Rand() % 20;
        fprintf(stderr, "n=%d ", n);
        if (Ty == "A") {
            for (int i = 1; i <= n; i ++) s[i] = '0';
        } else if (Ty == "B") {
            for (int i = 1; i <= n; i ++) s[i] = i & 1 ? '1' : '0';
        } else {
            int r = Rand() % 50 + 10;
            auto gen_k = [&] () -> int {
                int k = n, kk;
                for (int i = 1; i <= r; i ++) {
                    kk = Rand() % n + 1;
                    k = min(k, kk);
                }
                return k;
            };
            for (int i = 1, k = gen_k(); i <= n; i ++) {
                s[i] = '0' + Rand() % 2;
                if (i > 1 && -- k == 0) {
                    s[i] ^= 1;
                    k = gen_k();
                }
            }
        }
        s[n + 1] = 0;
        assert(strlen(s + 1) == n);
        fprintf(f, "%s\n", s + 1);
    }
    fprintf(stderr, "\n");
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(5, 10);
    gen_one(5, 50);
    gen_one(5, 300);
    gen_one(5, 2e3);
    gen_one(1, 5e6, "A");
    gen_one(1, 5e6, "B");
    gen_one(5, 1e5);
    gen_one(5, 5e6);

    return 0;
}