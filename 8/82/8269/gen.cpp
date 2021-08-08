#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;

int P1, P2;
int N, M, q[MAX_N];
char s[MAX_N];

void gen_write() {
    static char fn[100];
    sprintf(fn, "data/data%d-%d.in", P1, ++ P2);
    FILE *f = fopen(fn, "w");
    s[N + 1] = 0;
    fprintf(f, "%s\n", s + 1);
    fprintf(f, "%d\n", M);
    for (int i = 1; i <= M; i ++) {
        fprintf(f, "%d\n", q[i]);
    }
    fclose(f);
}

void gen1(int N_, int M_, int L, int Z = 26) {
    N = N_, M = M_;
    static int vis[MAX_N];
    for (int i = 1; i <= N; i ++) {
        if (i == 1 || (rand() << 15 | rand()) % L == 0) s[i] = rand() % Z + 'a';
        else s[i] = s[i - 1];
        vis[i] = 0;
    }
    for (int i = 1; i <= M; i ++) {
        do q[i] = (rand() << 15 | rand()) % N + 1;
        while (vis[q[i]]);
        vis[q[i]] = 1;
    }
    gen_write();
}
void gen2(int N_, int M_) {
    N = N_, M = M_;
    s[1] = 'a';
    for (int i = 2, j = 1; i <= N; i ++) {
        s[i] = s[i - j] == 'a' ? 'b' : 'a';
        if (i == j << 1) j <<= 1;
    }
    static int vis[MAX_N];
    for (int i = 1; i <= N; i ++) vis[i] = 0;
    for (int i = 1; i <= M; i ++) {
        do q[i] = (rand() << 15 | rand()) % N + 1;
        while (vis[q[i]]);
        vis[q[i]] = 1;
    }
    gen_write();
}

int main() {
    srand(12345);
    if (1) {
        P1 ++, P2 = 0;
        gen1(2, 2, 1);
        gen1(10, 10, 1);
        gen1(100, 100, 1);
        gen1(100, 100, 10);
        gen2(100, 100);
    }
    if (2) {
        P1 ++, P2 = 0;
        gen1(2000, 2000, 1);
        gen1(2000, 2000, 10);
        gen1(2000, 2000, 100);
        gen1(2000, 2000, 1e9);
        gen2(2000, 2000);
    }
    if (3) {
        P1 ++, P2 = 0;
        gen1(500000, 10, 1);
        gen1(500000, 10, 10);
        gen1(500000, 10, 100);
        gen1(500000, 10, 10000);
        gen2(500000, 10);
    }
    if (4) {
        P1 ++, P2 = 0;
        gen1(500000, 500000, 1, 2);
        gen1(500000, 500000, 10, 2);
        gen1(500000, 500000, 100, 2);
        gen1(500000, 500000, 10000, 2);
        gen2(500000, 500000);
    }
    if (5) {
        P1 ++, P2 = 0;
        gen1(500000, 500000, 1);
        gen1(500000, 500000, 10);
        gen1(500000, 500000, 100);
        gen1(500000, 500000, 10000);
        gen2(500000, 500000);
    }
    return 0;
}