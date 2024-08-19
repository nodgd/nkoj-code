#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11395);
int pid;
char fn[1000];

const int MAX_N = 600000 + 5;

void gen_one(int N, int K) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    static char s[MAX_N];
    for (int i = 0; i < N; i ++) {
        s[i] = 'B';
        s[i + N] = 'C';
    }
    shuffle(s, s + N + N, Rand);

    assert(2 <= N && N <= 300000);
    assert(1 <= K && K <= N - 1);
    fprintf(f, "%d %d\n", N, K);
    s[N + N] = 0;
    fprintf(f, "%s\n", s + N);
    s[N] = 0;
    fprintf(f, "%s\n", s);

    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(2, 1);
    gen_one(3, 1);
    gen_one(3, 2);
    gen_one(4, 2);
    gen_one(3e3, 2);
    gen_one(3e3, 3);
    gen_one(3e3, 101);
    gen_one(3e3, 1727);
    gen_one(3e3, 3e3 - 3);
    gen_one(3e3, 3e3 - 2);
    
    gen_one(3e5, 1);
    gen_one(3e5, 2);
    gen_one(3e5, 3);
    gen_one(3e5, 37);
    gen_one(3e5, 146);
    gen_one(3e5, 3811);
    gen_one(3e5, 27651);
    gen_one(3e5, 3e5 - 3);
    gen_one(3e5, 3e5 - 2);
    gen_one(3e5, 3e5 - 1);

    return 0;
}