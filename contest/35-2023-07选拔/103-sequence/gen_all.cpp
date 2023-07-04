#include <bits/stdc++.h>

using namespace std;

// mt19937 Rand(202307103 + 6666);
mt19937 Rand(202307103 + 2333); // gen_sample
int pid;
char fn[1000];

const int MAX_N = 300000 + 5;

char a[MAX_N], b[MAX_N * 3];

void gen_one(int N, int M, string Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    
    if (pid % 3 == 1) {
        N -= Rand() % (N / 100);
    } else if (pid % 2 == 1){
        M -= Rand() % (M / 100);
    }
    fprintf(stderr, "pid=%d, N=%d, M=%d\n", pid, N, M);
    int B = Ty == "p5k" ? 5000 : 1e9;

    for (int i = 0; i <= N; i ++) {
        b[i * 3] = b[i];
        b[i * 3 + 1] = (b[i] + 1) % 3;
        b[i * 3 + 2] = (b[i] + 2) % 3;
    }
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % 3 + '0';
    }
    for (int k = 1; k <= 5; k ++) {
        int l = Rand() % N + 1, r = Rand() % N + 1, p = Rand() % (N * 2);
        if (l > r) swap(l, r);
        for (; l <= r; l ++, p ++) {
            a[l] = b[p] + '0';
        }
    }
    if (Ty == "a+op") {
        for (int i = 1; i <= N; i ++) {
            a[i] = '0';
        }
    }
    a[N + 1] = 0;

    fprintf(f, "%d %d\n", N, M);
    fprintf(f, "%s\n", a + 1);
    for (int i = 1; i <= M; i ++) {
        int op = Rand() % 2 + 1, l, r, p;
        if (Ty == "a+op" || Ty == "op") op = 2;
        if (op == 1) {
            if (Rand() % 30 == 0) {
                l = Rand() % N + 1;
                r = a[l] - '0';
            } else {
                do {
                    l = Rand() % N + 1;
                    r = Rand() % 3;
                } while (a[l] == r + '0');
            }
            a[l] = r + '0';
            fprintf(f, "%d %d %d\n", op, l, r);
        } else {
            l = Rand() % N + 1;
            r = Rand() % N + 1;
            if (l > r) swap(l, r);
            p = Rand() % (B + 1);
            if (Rand() % 100 == 0) p = 0;
            else if (Rand() % 100 == 0) p = B;
            fprintf(f, "%d %d %d %d\n", op, l, r, p);
        }
    }
    fclose(f);
    sprintf(fn, "my-1.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(2500, 2500, "p5k");
    gen_one(3000, 3000, "p5k");
    gen_one(3500, 3500, "p5k");
    gen_one(4000, 4000, "p5k");
    gen_one(4500, 4500, "p5k");
    gen_one(5000, 5000, "p5k");

    gen_one(30000, 30000, "");
    gen_one(40000, 40000, "");
    gen_one(50000, 50000, "");

    gen_one(200000, 200000, "a+op");
    gen_one(250000, 250000, "a+op");
    gen_one(300000, 300000, "a+op");

    gen_one(200000, 200000, "op");
    gen_one(250000, 250000, "op");
    gen_one(300000, 300000, "op");

    gen_one(200000, 200000, "");
    gen_one(225000, 225000, "");
    gen_one(250000, 250000, "");
    gen_one(275000, 275000, "");
    gen_one(300000, 300000, "");

    return 0;
}