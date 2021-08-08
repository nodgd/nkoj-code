#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int P1, P2;
int N, Q, ex[MAX_N], ey[MAX_N];

void gen_write() {
    static char fn[100];
    sprintf(fn, "data/data%d-%d.in", P1, ++ P2);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d %d\n", N, Q);
    for (int i = 1; i <= Q; i ++) {
        fprintf(f, "%d %d\n", ex[i], ey[i]);
    }
    fclose(f);
}

void gen1(int N_, int Q_) { //互不相同
    N = N_, Q = Q_;
    Q = min(Q, N / 2);
    static int vis[MAX_N];
    for (int i = 1; i <= N; i ++) vis[i] = 0;
    for (int i = 1; i <= Q; i ++) {
        int x;
        do x = (rand() << 15 | rand()) % N + 1;
        while (vis[x]);
        ex[i] = x, vis[x] = 1;
        do x = (rand() << 15 | rand()) % N + 1;
        while (vis[x]);
        ey[i] = x, vis[x] = 1;
    }
    gen_write();
}
void gen2(int N_, int Q_) {     //纯随机
    N = N_, Q = Q_;
    for (int i = 1; i <= Q; i ++) {
        do {
            ex[i] = (rand() << 15 | rand()) % N + 1;
            ey[i] = (rand() << 15 | rand()) % N + 1;
        } while (ex[i] == ey[i]);
    }
    gen_write();
}
void gen3(int N_, int Q_, int m) {  //去重不超过m个
    N = N_, Q = Q_;
    m = min(m, N);
    static int vis[MAX_N], p[MAX_N];
    for (int i = 1; i <= N; i ++) vis[i] = 0;
    for (int i = 1; i <= m; i ++) {
        do p[i] = (rand() << 15 | rand()) % N + 1;
        while (vis[p[i]]);
        vis[p[i]] = 1;
    }
    for (int i = 1; i <= Q; i ++) {
        do {
            ex[i] = (rand() << 15 | rand()) % m + 1;
            ey[i] = (rand() << 15 | rand()) % m + 1;
        } while (ex[i] == ey[i]);
        ex[i] = p[ex[i]], ey[i] = p[ey[i]];
    }
    gen_write();
}
void gen4(int N_) {   //环
    N = N_, Q = N;
    static int p[MAX_N], q[MAX_N];
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        p[i] = p[j], p[j] = i;
        j = (rand() << 15 | rand()) % i + 1;
        q[i] = q[j], q[j] = i;
    }
    for (int i = 1; i <= N; i ++) {
        int j = q[i];
        ex[i] = p[j], ey[i] = j == N ? p[1] : p[j + 1];
    }
    gen_write();
}
void gen5(int N_) {     //树
    N = N_, Q = N - 1;
    static int fa[MAX_N], p[MAX_N];
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        p[i] = p[j], p[j] = i;
    }
    for (int i = 2, j; i <= N; i ++) {
        if (i <= N * 0.25) j = i >> 1;
        else if (i <= N * 0.50) j = i - 1;
        else if (i <= N * 0.75) j = rand() % 3 + 1;
        else j = (rand() << 15 | rand()) % (i - 1) + 1;
        fa[i] = j;
    }
    for (int i = 1; i <= Q; i ++) {
        int j = (rand() << 15 | rand()) % (N - 1) + 2;
        ex[i] = p[j], ey[i] = p[fa[j]];
    }
    gen_write();
}
void gen6(int N_, int Q_) { //无限制
    N = N_, Q = Q_;
    int m = sqrt(N);
    m = max(m, 50);
    m = min(m, N);
    static int p[MAX_N], vis[MAX_N];
    for (int i = 1; i <= N; i ++) vis[i] = 0;
    for (int i = 1; i <= m; i ++) {
        do p[i] = (rand() << 15 | rand()) % N + 1;
        while (vis[p[i]]);
        vis[p[i]] = 1;
    }
    for (int i = 1; i <= Q; i ++) {
        do {
            if (rand() % 2) {
                ex[i] = (rand() << 15 | rand()) % m + 1;
                ex[i] = p[ex[i]];
            } else {
                ex[i] = (rand() << 15 | rand()) % N + 1;
            }
            if (rand() % 2) {
                ey[i] = (rand() << 15 | rand()) % m + 1;
                ey[i] = p[ey[i]];
            } else {
                ey[i] = (rand() << 15 | rand()) % N + 1;
            }
        } while (ex[i] == ey[i]);
    }
    gen_write();
}


int main() {
    if (1) {
        P1 ++, P2 = 0;
        gen1(2, 1);
        gen1(30, 10);
        gen1(3000, 1000);
        gen1(200000, 100000);
    }
    if (2) {
        P1 ++, P2 = 0;
        gen2(2, 20);
        gen2(20, 20);
        gen2(2000, 20);
        gen2(200000, 20);
        gen6(2000, 20);
        gen6(2000, 20);
        gen6(200000, 20);
        gen6(200000, 20);
    }
    if (3) {
        P1 ++, P2 = 0;
        gen3(20, 200000, 20);
        gen3(2000, 200000, 20);
        gen3(200000, 200000, 20);
        gen6(20, 200000);
    }
    if (4) {
        P1 ++, P2 = 0;
        gen4(2);
        gen4(3);
        gen4(20);
        gen4(2000);
        gen4(200000);
    }
    if (5) {
        P1 ++, P2 = 0;
        gen5(2);
        gen5(3);
        gen5(20);
        gen5(2000);
        gen5(200000);
    }
    if (6) {
        P1 ++, P2 = 0;
        gen2(2, 200000);
        gen2(200000, 2);
        gen2(2000, 200000);
        gen2(200000, 2000);
        gen2(200000, 200000);
        gen2(200000, 200000);
    }
    if (7) {
        P1 ++, P2 = 0;
        gen2(200000, 200000);
        gen2(200000, 200000);
        gen3(200000, 200000, 50);
        gen3(200000, 200000, 5000);
        gen4(200000);
        gen5(200000);
        gen6(200000, 200000);
        gen6(200000, 200000);
    }
    return 0;
}