#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x717a);
int pid;
char fn[1000];

void gen_one(int N, int Ty = 0) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    if (pid % 3 != 1) N -= Rand() % 10;
    int A, B, ans;
    do {
        A = Rand() % (N + 1);
        B = Rand() % (N + 1);
    } while (A + B == 0 || A + B > N * 1.36 || Rand() % 8);
    if (Ty == 1) {
        do {
            A = Rand() % (N + 1);
            B = Rand() % (N + 1);
        } while (A + B < N * 1.5);
    }
    fprintf(f, "%d %d %d\n", N, A, B);

    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
    sprintf(fn, "data/%d.out", pid);
    f = fopen(fn, "r");
    fscanf(f, "%d", &ans);
    fclose(f);
    printf("pid=%d, N=%d,A=%d,B=%d, ans=%d\n", pid, N, A, B, ans);
}

int main() {
    gen_one(10);
    gen_one(1000, 1);
    gen_one(1000);
    gen_one(1000);
    gen_one(1e5);
    gen_one(1e5);
    gen_one(1e5);
    gen_one(5e6);
    gen_one(5e6);
    gen_one(5e6);
    return 0;
}