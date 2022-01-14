#include <bits/stdc++.h>

using namespace std;

mt19937 Rand;
int sid, pid, www;
FILE *f;
char fn[100];

const int MAX_N = 500000 + 5;

int N;
int w[MAX_N], fath[MAX_N];
int du[MAX_N];

void gen_write() {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    f = fopen(fn, "w");
    fprintf(f, "%d\n", N);
    static int p[MAX_N];
    for (int i = 1; i <= N; i ++) p[i] = i;
    if (sid != 3) shuffle(p + 1, p + 1 + N, Rand);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", w[p[i]], i < N ? ' ' : '\n');
    }
    for (int i = 2; i <= N; i ++) {
        int x = p[i], y = p[fath[i]];
        if (Rand() & 2) swap(x, y);
        fprintf(f, "%d %d\n", x, y);
    }
    fclose(f);
}
void gen_w() {
    for (int i = 2; i <= N; i ++) fath[i] = min(max(fath[i], 1), i - 1);
    for (int i = 1; i <= N; i ++) du[i] = 0;
    for (int i = 2; i <= N; i ++) du[i] ++, du[fath[i]] ++;
    for (int i = 1; i <= N; i ++) {
        int d = max(du[i], 1);
        w[i] = Rand() % d + 1;
    }
    gen_write();
}
void gen_rand() {
    for (int i = 2; i <= N; i ++) {
        fath[i] = Rand() % (i - 1) + 1;
    }
    gen_w();
}
void gen_star() {
    for (int i = 2; i <= N; i ++) {
        fath[i] = 1;
    }
    gen_w();
}
void gen_line() {
    for (int i = 2; i <= N; i ++) {
        fath[i] = i - 1;
    }
    gen_w();
}
void gen_binary() {
    for (int i = 2; i <= N; i ++) {
        fath[i] = i >> 1;
    }
    gen_w();
}
void gen_mix() {
    for (int i = 2; i <= N; i ++) {
        fath[i] = i >> 1;
        if (i > N * 0.25) fath[i] = i - 1;
        if (i > N * 0.50) fath[i] = Rand() % 3 + 1;
        if (i > N * 0.75) fath[i] = Rand() % (i - 1) + 1;
    }
    gen_w();
}
void gen_du3() {
    for (int i = 1; i <= N; i ++) du[i] = 0;
    for (int i = 2; i <= N; i ++) {
        do {
            fath[i] = i - 1 - Rand() % 5;
            if (i > N * 0.5) fath[i] = Rand() % (i - 1) + 1;
            fath[i] = max(fath[i], 1);
        } while (du[fath[i]] >= 3);
    }
    gen_w();
}

void gen_sub_1() {
    sid = 1, pid = 0;
    www = 0;
    for (N = 1; N <= 5; N ++) {
        gen_rand();
        if (N > 2) gen_star();
        if (N > 3) gen_line();
    }
    N = 1000;
    gen_rand();
    gen_star();
    gen_line();
    gen_binary();
    gen_mix();
    www = 1;
    gen_rand();
    gen_binary();
    gen_mix();
    printf("sub1 ok\n");
}
void gen_sub_2() {
    sid = 2, pid = 0;
    www = 0;
    N = 10000;
    gen_rand();
    gen_star();
    gen_line();
    gen_binary();
    gen_mix();
    www = 1;
    gen_rand();
    gen_binary();
    gen_mix();
    printf("sub2 ok\n");
}
void gen_sub_3() {
    sid = 3, pid = 0;
    www = 0;
    N = 1;
    gen_line();
    N = 2;
    gen_line();
    N = 3;
    gen_line();
    N = 4;
    gen_star();
    gen_line();
    N = 5;
    gen_binary();
    gen_line();
    gen_du3();
    N = 500000;
    gen_rand();
    gen_rand();
    gen_rand();
    gen_rand();
    gen_rand();
    www = 1;
    gen_rand();
    gen_rand();
    printf("sub3 ok\n");
}
void gen_sub_4() {
    sid = 4, pid = 0;
    www = 0;
    N = 1;
    gen_line();
    N = 2;
    gen_line();
    N = 3;
    gen_line();
    N = 4;
    gen_star();
    gen_line();
    N = 5;
    gen_binary();
    gen_line();
    gen_du3();

    N = 500000;
    gen_du3();
    gen_du3();
    gen_du3();
    gen_du3();
    gen_binary();
    gen_line();
    gen_line();
    www = 1;
    gen_du3();
    gen_binary();
    gen_line();
    printf("sub4 ok\n");
}
void gen_sub_5() {
    sid = 5, pid = 0;
    www = 0;
    N = 500000;
    gen_rand();
    gen_star();
    gen_line();
    gen_binary();
    gen_mix();
    www = 1;
    gen_rand();
    gen_binary();
    gen_mix();
    gen_du3();
    printf("sub5 ok\n");
}

int main() {
    Rand.seed(0x909d909d);
    gen_sub_1();
    gen_sub_2();
    gen_sub_3();
    gen_sub_4();
    gen_sub_5();
    return 0;
}