#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, D, A, P;
int a[MAX_N];
double S;

void write() {
    static char fn[100];
    P ++;
    sprintf(fn, "data/data%d.in", P);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d %d\n", N, D);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    fclose(f);
}
void gen(int D_ = 1) {
    D = (rand() % 9 + 1) * D_;
    for (int i = 1; i <= N; i ++) {
        a[i] = 1;
    }
    double s = 0;
    const int p[] = {2, 3, 5, 7, 3, 7, 11, 2};
    for (int i = 1; i <= N * 5; i ++) {
        int j = (rand() << 15 | rand()) % N + 1;
        int t = p[rand() % 8];
        if (a[j] * t <= A && s + log(t) <= S) {
            a[j] *= t;
            s += log(t);
        }
    }
    write();
}

// a[i]个位是0,2,4,6,8,1,5,9，无法凑出D=3,7的乘积
void gen_no1() {
    D = rand() % 2 ? 3 : 7;
    double s = 0;
    for (int i = 1; i <= N; i ++) {
        do {
            a[i] = rand() % 10 + 1;
        } while (a[i] == 3 || a[i] == 7);
        s += log(a[i]);
    }
    while (s * 2 > S) {
        int i = (rand() << 15 | rand()) % N + 1;
        s -= log(a[i]), a[i] = 1;
    }
    for (int i = 1; i <= N * 100; i ++) {
        int j = (rand() << 15 | rand()) % N + 1;
        double s_ = s - log(a[j]) + log(a[j] + 10);
        if (a[j] + 10 <= A && s_ <= S) {
            a[j] += 10;
            s = s_;
        }
    }
    write();
}

// a[i]个位没有0,2,5，无法凑出D=0的乘积
void gen_no2() {
    D = 0;
    double s = 0;
    for (int i = 1; i <= N; i ++) {
        do {
            a[i] = rand() % 9 + 1;
        } while (a[i] == 2 || a[i] == 5);
        s += log(a[i]);
    }
    while (s * 2 > S) {
        int i = (rand() << 15 | rand()) % N + 1;
        s -= log(a[i]), a[i] = 1;
    }
    for (int i = 1; i <= N * 50; i ++) {
        int j = (rand() << 15 | rand()) % N + 1;
        double s_ = s - log(a[j]) + log(a[j] + 10);
        if (a[j] + 10 <= A && s_ <= S) {
            a[j] += 10;
            s = s_;
        }
    }
    write();
}

int main() {
    srand(12345);
    for (int i = 1; i <= 1e9; i += rand());

    A = 1000, S = log(1e18);    //  /prod\leq10^{18}
    N = 16, gen(), gen_no1();
    N = 20, gen(), gen();
    N = 100, gen(), gen();
    N = 100000, gen(), gen();

    N = 100000, S = 1e18;
    gen(0), gen(0), gen(0), gen_no2(); //D=0
    gen(), gen(), gen(), gen(), gen(), gen(), gen(), gen();     //无限制

    return 0;
}