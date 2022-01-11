#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;

mt19937 Rand;
int pid, qid;
int N, P;
int p[MAX_N];
int a[MAX_N], g[MAX_N];

void gen_limit() {
    N = pid == 1 ? 10 :
        pid == 2 ? 20 :
        pid == 3 ? 300 :
        pid == 4 ? 5000 :
        pid == 7 ? 100000 :
        500000;
    if (N >= 100 && Rand() % 3) {
        N -= Rand() % (N / 10);
    }
    P = pid == 5 ? 100 :
        pid == 6 ? 5000 :
        N;
}
void gen_write() {
    static char fn[100];
    sprintf(fn, "data/%d-%02d.in", pid, ++ qid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", p[i], i < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.ans", pid, qid, pid, qid);
    int t = clock();
    system(fn);
    printf("pid=%d, qid=%d, clock=%d\n", pid, qid, clock() - t);
}

void gen_random_array() {
    gen_limit();
    for (int i = 1; i <= N; i ++) a[i] = i;
    shuffle(a + 1, a + 1 + N, Rand);
    int n = 0;
    for (int i = 1; i <= N; i ++) {
        int j = lower_bound(g, g + n + 1, a[i]) - g;
        p[i] = max(p[i - 1], j);
        // printf("%d,%d %c", a[i], j, i < N ? ' ' : '\n');
        g[j] = a[i];
        n = max(n, j);
    }
    gen_write();
}
void gen_random_pre(double d) {
    gen_limit();
    d = d * P / N;
    do {
        double f = 1;
        for (int i = 1; i <= N; i ++) {
            p[i] = f;
            f += d * Rand() / Rand.max();
        }
    } while (p[N] > P);
    gen_write();
}
void gen_increasing() {
    gen_limit();
    if (P < N) return;
    for (int i = 1; i <= N; i ++) p[i] = i;
    gen_write();
}
void gen_decreasing() {
    gen_limit();
    for (int i = 1; i <= N; i ++) p[i] = 1;
    gen_write();
}
void gen_nosolution() {
    gen_limit();
    for (int i = 1; i <= N; i ++) {
        p[i] = Rand() % P + 1;
    }
    sort(p + 1, p + 1 + N);
    for (int i = 1; i * i * i <= N; i ++) {
        int j = Rand() % N + 1;
        int k = Rand() % N + 1;
        swap(j, k);
    }
    gen_write();
}

int main() {
    Rand.seed(0x90e90e);

    pid = 1, qid = 0;
    gen_random_array();
    gen_random_array();
    gen_random_array();
    gen_random_pre(0.4);
    gen_random_pre(0.8);
    gen_random_pre(1.2);
    gen_random_pre(1.6);
    gen_random_pre(2.0);
    gen_increasing();
    gen_decreasing();
    gen_nosolution();
    gen_nosolution();

    pid = 2, qid = 0;
    gen_random_array();
    gen_random_array();
    gen_random_array();
    gen_random_pre(0.4);
    gen_random_pre(0.8);
    gen_random_pre(1.2);
    gen_random_pre(1.6);
    gen_random_pre(2.0);
    gen_increasing();
    gen_decreasing();
    gen_nosolution();
    gen_nosolution();

    pid = 3, qid = 0;
    gen_random_array();
    gen_random_array();
    gen_random_array();
    gen_random_pre(0.4);
    gen_random_pre(0.8);
    gen_random_pre(1.2);
    gen_random_pre(1.6);
    gen_random_pre(2.0);
    gen_increasing();
    gen_decreasing();
    gen_nosolution();
    gen_nosolution();

    pid = 4, qid = 0;
    gen_random_array();
    gen_random_array();
    gen_random_array();
    gen_random_pre(0.4);
    gen_random_pre(0.8);
    gen_random_pre(1.2);
    gen_random_pre(1.6);
    gen_random_pre(2.0);
    gen_increasing();
    gen_decreasing();
    gen_nosolution();
    gen_nosolution();

    pid = 5, qid = 0;
    gen_random_array();
    gen_random_array();
    gen_random_array();
    gen_random_pre(0.4);
    gen_random_pre(0.8);
    gen_random_pre(1.2);
    gen_random_pre(1.6);
    gen_random_pre(2.0);
    gen_increasing();
    gen_decreasing();
    gen_nosolution();
    gen_nosolution();

    pid = 6, qid = 0;
    gen_random_array();
    gen_random_array();
    gen_random_array();
    gen_random_pre(0.4);
    gen_random_pre(0.8);
    gen_random_pre(1.2);
    gen_random_pre(1.6);
    gen_random_pre(2.0);
    gen_increasing();
    gen_decreasing();
    gen_nosolution();
    gen_nosolution();

    pid = 7, qid = 0;
    gen_random_array();
    gen_random_array();
    gen_random_array();
    gen_random_pre(0.4);
    gen_random_pre(0.8);
    gen_random_pre(1.2);
    gen_random_pre(1.6);
    gen_random_pre(2.0);
    gen_increasing();
    gen_decreasing();
    gen_nosolution();
    gen_nosolution();

    pid = 8, qid = 0;
    gen_random_array();
    gen_random_array();
    gen_random_array();
    gen_random_pre(0.4);
    gen_random_pre(0.8);
    gen_random_pre(1.2);
    gen_random_pre(1.6);
    gen_random_pre(2.0);
    gen_increasing();
    gen_decreasing();
    gen_nosolution();
    gen_nosolution();

    return 0;
}