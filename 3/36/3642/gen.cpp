#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand;
typedef unsigned long long u64;

const int MAX_N = 200000 + 5;
int T, N, a[MAX_N];

void gen_random() {
    static u64 b[MAX_N], c[MAX_N];
    while (1) {
        int k = Rand() & 1, n;
        b[0] = Rand();
        for (int i = 1; i <= N; i ++, k ^= 1) {
            if (k) {
                do b[i] = Rand();
                while (b[i - 1] <= b[i]);
            } else {
                do b[i] = Rand();
                while (b[i - 1] >= b[i]);
            }
        }
        for (int i = 1; i <= N; i ++) c[i] = b[i];
        sort(c + 1, c + 1 + N);
        n = unique(c + 1, c + 1 + N) - c - 1;
        if (n < N) continue;
        for (int i = 1; i <= N; i ++) {
            a[i] = lower_bound(c + 1, c + 1 + N, b[i]) - c;
        }
        break;
    }
}
void gen_191919() {
    vector<int> b, c;
    for (int i = 1; i < N + 1 - i; i ++) {
        b.push_back(i);
        c.push_back(N + 1 - i);
    }
    if (N & 1) b.push_back(N + 1 >> 1);
    shuffle(b.begin(), b.end(), Rand);
    shuffle(c.begin(), c.end(), Rand);
    for (int i = 1; i <= N; i += 2) {
        a[i] = b[i >> 1];
    }
    for (int i = 2; i <= N; i += 2) {
        a[i] = c[i - 2 >> 1];
    }
}
void gen_214365() {
    for (int i = 1, x = 0; i + 1 <= N; i += 2) {
        a[i + 1] = ++ x;
        a[i] = ++ x;
    }
    if (N & 1) a[N] = N;
}
void validate() {
    for (int i = 2; i < N; i ++) {
        if ((a[i] > a[i - 1]) != (a[i] > a[i + 1])) {
            fprintf(stderr, "error i=%d\n", i);
            exit(0);
        }
    }
}

void gen() {
    vector<int> n;
    n.resize(T);
    for (int i = 0; i < T; i ++) n[i] = 3;
    for (int i = T * 3; i <= 200000; i ++) {
        int j = Rand() % T;
        n[j] ++;
    }
    static int pid, cid;
    static char fn[100];
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    fprintf(f, "%d\n", T);
    if (T == 1) {
        N = n[0];
        cid ++;
        if (cid <= 2) gen_random();
        else if (cid == 3) gen_191919();
        else if (cid == 4) gen_214365();
        fprintf(f, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
        }
        validate();
    } else {
        for (int tid = 0; tid < T; tid ++) {
            N = n[tid];
            if (tid == 0) {
                gen_214365();
            } else if (tid <= 2) {
                gen_191919();
            } else {
                gen_random();
            }
            fprintf(f, "%d\n", N);
            for (int i = 1; i <= N; i ++) {
                fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
            }
            validate();
        }
    }
    fclose(f);
}
int main() {
    Rand.seed(11223344);
    T = 1, gen();
    T = 1, gen();
    T = 1, gen();
    T = 1, gen();
    T = 10, gen();
    T = 1000, gen();
    T = 200000 / 3, gen();
    return 0;
}