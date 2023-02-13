#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10175);
int pid;
char fn[100];

const int MAX_N = 100000 + 5;

int N, M, Q;

void gen_sample() {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "5 5 5\n1 1 4 5 4\n4 1 4 1 10\n1 3 3 3 3\n1 1 5 5 8\n2 4 4 5 8\n2 1 2 1\n4 1 5 4\n1 2 3 5\n2 1 5 3\n1 3 5 5\n");
    fclose(f);
    sprintf(fn, "data/%d.out", pid);
    f = fopen(fn, "w");
    fprintf(f, "12\n22\n20\n22\n20\n");
    fclose(f);
}

void gen_one(int N_, int M_, int Q_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_, M = M_, Q = Q_;
    fprintf(f, "%d %d %d\n", N, M, Q);
    for (int i = 1; i <= M; i ++) {
        int l1, r1, l2, r2, x;
        l1 = Rand() % N + 1;
        r1 = Rand() % N + 1;
        if (l1 > r1) swap(l1, r1);
        l2 = Rand() % N + 1;
        r2 = Rand() % N + 1;
        if (l2 > r2) swap(l2, r2);
        x = Rand() >> 1, x += !x;
        fprintf(f, "%d %d %d %d %d\n", l1, l2, r1, r2, x);
    }
    for (int i = 1; i <= Q; i ++) {
        int l1, r1, l2, r2;
        l1 = Rand() % N + 1;
        r1 = Rand() % N + 1;
        if (l1 > r1) swap(l1, r1);
        l2 = Rand() % N + 1;
        r2 = Rand() % N + 1;
        if (l2 > r2) swap(l2, r2);
        fprintf(f, "%d %d %d %d\n", l1, l2, r1, r2);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}
void gen_good(int N_, int M_, int Q_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_, M = M_, Q = Q_;
    fprintf(f, "%d %d %d\n", N, M, Q);
    for (int i = 1; i <= M; i ++) {
        int l1, r1, l2, r2, x;
        if (Rand() % 5) {
            l1 = Rand() % N + 1;
            r1 = Rand() % N + 1;
            if (l1 > r1) swap(l1, r1);
            l2 = Rand() % N + 1;
            r2 = Rand() % N + 1;
            if (l2 > r2) swap(l2, r2);
            x = Rand() % 100000 + 1;
        } else {
            do {
                l1 = Rand() % N + 1;
                r1 = l1 + Rand() % 10;
            } while (r1 > N);
            do {
                l2 = Rand() % N + 1;
                r2 = l2 + Rand() % 10;
            } while (r2 > N);
            x = Rand() >> 1, x += !x;
        }
        fprintf(f, "%d %d %d %d %d\n", l1, l2, r1, r2, x);
    }
    for (int i = 1; i <= Q; i ++) {
        int l1, r1, l2, r2;
        l1 = Rand() % N + 1;
        r1 = Rand() % N + 1;
        if (l1 > r1) swap(l1, r1);
        l2 = Rand() % N + 1;
        r2 = Rand() % N + 1;
        if (l2 > r2) swap(l2, r2);
        fprintf(f, "%d %d %d %d\n", l1, l2, r1, r2);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}



int main() {
    gen_sample();
    gen_one(1, 5e4, 5e5);
    gen_good(1, 5e4, 5e5);
    gen_one(500, 500, 5e5);
    gen_good(500, 500, 5e5);
    gen_one(2000, 5e4, 5e5);
    gen_good(2000, 5e4, 5e5);
    gen_one(5e4, 2000, 2000);
    gen_good(5e4, 2000, 2000);
    gen_one(5e4, 5e4, 5e5);
    gen_good(5e4, 5e4, 5e5);
    return 0;
}