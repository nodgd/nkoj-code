#include <bits/stdc++.h>

using namespace std;

int N, P;
char s[5000 + 5], fn[100];

void write() {
    s[N + 1] = 0;
    P ++;
    sprintf(fn, "data/data%d.in", P);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%s\n", s + 1);
    fclose(f);
}
void gen(double fr) {
    for (int i = 1; i <= N; i ++) {
        s[i] = '0' + (rand() <= RAND_MAX * fr);
    }
    write();
}
void gen2(int d) {
    for (int i = 1; i <= N; i ++) {
        s[i] = 0;
        if (i == 1) s[i] = 1;
        if (rand() % d == 0) s[i] = 1;
        s[i] ^= s[i - 1];
    }
    for (int i = 1; i <= N; i ++) {
        s[i] += '0';
    }
    write();
}
void gen3(int x) {
    N = log2(x) + 1;
    for (int i = 0; i < N; i ++) {
        s[N - i] = '0' + (x  >> i & 1);
    }
    write();
}

int main() {
    srand(12345);
    N = 5000;
    for (int i = 1; i <= 10; i ++) gen(i * 0.1);
    gen2(5), gen2(20), gen2(50), gen2(200), gen2(1000);
    for (int i = 1; i <= 35; i ++) gen3(i);
    return 0;
}