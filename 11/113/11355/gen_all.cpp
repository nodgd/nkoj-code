#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11355);
int pid;
char fn[1000];

void gen_one(int N, string Ty = "") {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    fprintf(f, "%d\n", N);
    for (int i = 2; i <= N; i ++) {
        int j = i >> 1;
        if (i > N * 0.3) {
            j = i - 1;
            if (Rand() % 100 == 0) j = Rand() % (i - 1) + 1;
        }
        fprintf(f, "%d%c", j, i < N ? ' ' : '\n');
    }
    int B = 1e9 + 7;
    for (int i = 1; i <= N; i ++) {
        int b = Rand() % B;
        if (Ty == "A") b = 1;
        fprintf(f, "%d%c", b, i < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(10);
    gen_one(20);
    gen_one(100);
    gen_one(350);
    gen_one(3000, "A");
    gen_one(3000);
    gen_one(5000);

}