#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11640);
int pid;
char fn[1000];

const int MAX_N = 2000000 + 5;

void gen_one(int N_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    static char s[MAX_N];
    int T = 1000000 / N_;
    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        int N = N_;
        for (; N > 2 && Rand() % 3; N --);

        int w = 0, b = 0;
        for (int i = 0; i < N << 1; i ++) {
            if (w == N) s[i] = 'B';
            else if (b == N) s[i] = 'W';
            else s[i] = Rand() % 2 ? 'W' : 'B';
            (s[i] == 'W' ? w : b) ++;
        }
        if (tid > 1 && Rand() % 3 == 0) {
            for (int i = N * (Rand() % 10 + 1); i >= 1; i --) {
                int l = Rand() % N + 0;
                int r = Rand() % N + N;
                if (s[l] < s[r]) swap(s[l], s[r]);
            }
        }
        s[N * 2] = 0;
        assert(strlen(s) == N * 2);

        fprintf(f, "%d\n", N);
        fprintf(f, "%s\n", s);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(100);
    gen_one(1e4);
    gen_one(1e5);
    gen_one(1e6);
    return 0;
}