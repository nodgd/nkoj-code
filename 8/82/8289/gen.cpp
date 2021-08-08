#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 250000 + 5;

int P1 = 0, P2 = 0;
int N, K, fath[MAX_N], dis[MAX_N];

//输出到文件
void gen_write() {
    static char fn[100];
    sprintf(fn, "data/data%d-%02d.in", P1, ++ P2);
    FILE *f = fopen(fn, "w");
    static int p[MAX_N];
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        if (P1 == 2) j = i;
        p[i] = p[j], p[j] = i;
    }
    fprintf(f, "%d\n", N);
    for (int i = 2; i <= N; i ++) {
        fprintf(f, "%d %d\n", p[fath[i]], p[i]);
    }
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", dis[p[i]], i < N ? ' ' : '\n');
    }
    fclose(f);
}

//生成K个宝藏，计算dis
void gen_dis() {
    static int b[MAX_N], f0[MAX_N], f1[MAX_N], f2[MAX_N];
    for (int i = 1; i <= N; i ++) {
        b[i] = i <= K;
        f0[i] = f1[i] = f2[i] = -1e9;
    }
    random_shuffle(b + 1, b + 1 + N);
    random_shuffle(b + 1, b + 1 + (N >> 1));
    random_shuffle(b + 1 + (N >> 1), b + 1 + N);
    auto upd = [&] (int &a0, int &a1, int b) {
        if (a0 < b) a1 = a0, a0 = b;
        else if (a1 < b) a1 = b;
    };
    for (int i = N, j; j = fath[i], i >= 1; i --) {
        if (b[i]) upd(f0[i], f1[i], 0);
        if (j) upd(f0[j], f1[j], f0[i] + 1);
    }
    for (int i = 2, j; j = fath[i], i <= N; i ++) {
        f2[i] = max(f0[j] == f0[i] + 1 ? f1[j] : f0[j], f2[j]) + 1;
    }
    for (int i = 1; i <= N; i ++) {
        dis[i] = max(f0[i], f2[i]);
    }
}

//随机树
void gen_1_rand(int N_, int K_) {
    N = N_, K = K_;
    for (int i = 2; i <= N; i ++) {
        fath[i] = (rand() << 15 | rand()) % (i - 1) + 1;
    }
    gen_dis(), gen_write();
}
//二叉堆
void gen_2_heap(int N_, int K_) {
    N = N_, K = K_;
    for (int i = 2; i <= N; i ++) {
        fath[i] = i >> 1;
    }
    gen_dis(), gen_write();
}
//s=-1长链  s=0爪
void gen_3_line(int N_, int K_, int s = -1) {
    N = N_, K = K_;
    for (int i = 2; i <= N; i ++) {
        fath[i] = rand() % 10007 == s ? 1 : i - 1;
    }
    gen_dis(), gen_write();
}
//星型
void gen_4_star(int N_, int K_) {
    N = N_, K = K_;
    for (int i = 2; i <= N; i ++) {
        fath[i] = 1;
    }
    gen_dis(), gen_write();
}
//对称
void gen_5_symm(int N_, int K_) {
    N = N_ & ~1, K = K_;
    for (int i = 2; i <= N >> 1; i ++) {
        fath[i] = 
        i <= N >> 1 ? max(1, i - 1 - rand() % 5) :
        i == (N >> 1) + 1 ? 1 : fath[i - (N >> 1)] + (N >> 1);
    }
    gen_dis(), gen_write();
}
//混合
void gen_6_mix(int N_, int K_) {
    N = N_, K = K_;
    for (int i = 2; i <= N; i ++) {
        if (i <= N * 0.25) fath[i] = i >> 1;
        else if (i <= N * 0.50) fath[i] = i - 1;
        else if (i <= N * 0.75) fath[i] = rand() % 3 + 1;
        else fath[i] = (rand() << 15 | rand()) % (i - 1) + 1;
    }
    gen_dis(), gen_write();
}

int main() {
    if (1) {
        P1 ++, P2 = 0;
        int n = 20, k = n / 5;
        gen_1_rand(n, 1);
        gen_1_rand(n, k);
        gen_6_mix(n, 1);
        gen_6_mix(n, n);
        gen_6_mix(n, k);
    }
    if (2) {
        P1 ++, P2 = 0;
        int n = 250000;
        gen_3_line(n, 1);
        gen_3_line(n, 2);
        gen_3_line(n, 100);
        gen_3_line(n, 3000);
        gen_3_line(n, 100000);
    }
    if (3) {
        P1 ++, P2 = 0;
        int n = 250000, k = 1;
        gen_1_rand(n, k);
        gen_2_heap(n, k);
        gen_3_line(n, k);
        gen_4_star(n, k);
        gen_5_symm(n, k);
        gen_6_mix(n, k);
    }
    if (4) {
        P1 ++, P2 = 0;
        int n = 250000, k = 2;
        gen_1_rand(n, k);
        gen_2_heap(n, k);
        gen_3_line(n, k);
        gen_3_line(n, k, 0);
        gen_4_star(n, k);
        gen_5_symm(n, k);
        gen_6_mix(n, k);
    }
    if (5) {
        P1 ++, P2 = 0;
        int n = 250, k = sqrt(n);
        gen_1_rand(n, 1);
        gen_1_rand(n, k);
        gen_6_mix(n, 1);
        gen_6_mix(n, k);
        gen_6_mix(n, n);
    }
    if (6) {
        P1 ++, P2 = 0;
        int n = 2500, k = sqrt(n);
        gen_1_rand(n, 1);
        gen_1_rand(n, k);
        gen_6_mix(n, 1);
        gen_6_mix(n, k);
        gen_6_mix(n, n);
    }
    if (7) {
        P1 ++, P2 = 0;
        int n = 250000, k = 1;
        gen_1_rand(n, k);
        gen_6_mix(n, k);

        k = 189;
        gen_1_rand(n, k);
        gen_2_heap(n, k);
        gen_3_line(n, k);
        gen_3_line(n, k, 0);
        gen_4_star(n, k);
        gen_5_symm(n, k);
        gen_6_mix(n, k);

        k = 13579;
        gen_1_rand(n, k);
        gen_2_heap(n, k);
        gen_3_line(n, k);
        gen_3_line(n, k, 0);
        gen_4_star(n, k);
        gen_5_symm(n, k);
        gen_6_mix(n, k);

        k = n;
        gen_6_mix(n, k);
    }
    return 0;
}