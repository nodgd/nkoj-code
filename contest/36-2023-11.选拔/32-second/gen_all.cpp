#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x360032);
int pid;
char fn[1000];

void gen_one(int N_, int V) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int N = N_;
    int M = N_;
    if (pid <= 10 && (pid & 1)) (Rand() & 1 ? N : M) --;
    int C = Rand() % (V + 1);
    if (pid == 105 || pid == 6) C = V;
    if (pid == 9) C = Rand() % (V - 1) + 1;

    fprintf(f, "%d %d %d\n", N, M, C);
    for (int i = 1; i <= N; i ++) {
        int a = Rand() % (V + 1);
        if (pid == 105) {
            if (Rand() % 5) a = C;
        } else if (pid == 6 || pid == 8) {
            if (Rand() % 50) a = C;
        } else if (pid == 2) {
            for (; a == C; a = Rand() % (V + 1));
        } else if (pid == 9) {
            a = i == N / 2 ? C : 
                i == N / 2 - 1 || i == N ? V :
                Rand() % C;
        } else {
            if (Rand() % 3 == 0) a = C;
        }
        fprintf(f, "%d%c", a, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        int a = Rand() % (V + 1);
        if (pid == 105) {
            if (Rand() % 5) a = C;
        } else if (pid == 6 || pid == 8) {
            if (Rand() % 50) a = C;
        } else if (pid == 2) {
            for (; a == C; a = Rand() % (V + 1));
        } else if (pid == 9) {
            a = i == N / 2 ? C : 
                i == N / 2 - 1 || i == N ? V :
                Rand() % C;
        } else {
            if (Rand() % 3 == 0) a = C;
        }
        fprintf(f, "%d%c", a, i < M ? ' ' : '\n');
    }
    fclose(f);

    sprintf(fn, "my-1.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    pid = 103;
    gen_one(1000, 10);
    gen_one(1000, 1000);

    pid = 0;
    gen_one(10, 10);
    gen_one(10, 10);
    gen_one(10, 10);
    gen_one(10, 1000);
    gen_one(10, 1000);
    gen_one(1000, 10);
    gen_one(1000, 10);
    gen_one(1000, 1000);
    gen_one(1000, 1000);
    gen_one(1000, 1000);
}