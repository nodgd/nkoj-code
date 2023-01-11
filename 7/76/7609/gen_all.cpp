#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(760900);
int sid, pid;
char fn[1000];

void gen_one(int N, int A) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", N);
    auto gen_pair = [&] (int &a, int &b) {
        do {
            a = 0, b = 0;
            for (int i = 0; 1 << i <= A; i ++) {
                int k = Rand() % 3;
                if (k == 0) a |= 1 << i;
                if (k == 1) b |= 1 << i;
            }
        } while (a > A || b > A);
    };
    for (int i = 1; i <= N; i ++) {
        int a, b, c, d;
        gen_pair(a, b), gen_pair(c, d);
        fprintf(f, "%d %d %d %d\n", a, b, c, d);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(5, 5);

    sid = 2;
    gen_one(100, 100);

    sid = 3;
    gen_one(1000, 1000);

    sid = 4;
    gen_one(1e5, 1e5);

    sid = 5;
    gen_one(1e5, 1e9);

    return 0;
}