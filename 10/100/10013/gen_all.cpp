#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x100b);
int sid, pid;
char fn[1000];

const int MAX_N = 1000000 + 5;
const int A = 1e9;

int N, go[MAX_N];
int a[MAX_N], b[MAX_N], c[MAX_N];


void gen_write() {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", go[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", b[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", c[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        assert(1 <= go[i] && go[i] <= N && go[i] != i);
        assert(1 <= a[i] && a[i] <= A);
        assert(1 <= b[i] && b[i] <= A);
        assert(1 <= c[i] && c[i] <= A);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}
void gen_one(int N_, int ty) {
    N = N_;
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % A + 1;
        b[i] = Rand() % A + 1;
        c[i] = Rand() % A + 1;
    }
    static int p[MAX_N];
    for (int i = 1; i <= N; i ++) {
        p[i] = i;
    }
    shuffle(p + 1, p + 1 + N, Rand);
    if (ty == 1) {
        for (int i = 1; i <= N; i ++) {
            do {
                go[i] = Rand() % N + 1;
            } while (go[i] == i);
        }
    } else if (ty == 2) {
        go[1] = Rand() % (N - 1) + 2;
        for (int i = 2; i <= N; i ++) {
            go[i] = Rand() % (i - 1) + 1;
        }
    } else if (ty == 3) {
        for (int i = 1; i <= N; i ++) {
            go[p[i]] = p[i % N + 1];
        }
    } else if (ty == 4) {
        for (int i = 1, j; i <= N; i ++) {
            if (p[i] == i) {
                j = Rand() % N + 1;
                swap(p[i], p[j]);
            }
        }
        for (int i = 1; i <= N; i ++) {
            go[i] = p[i];
        }
    } else if (ty == 5) {
        go[p[1]] = p[N - Rand() % (N / 4)];
        for (int i = 2; i <= N; i ++) {
            go[p[i]] = p[i >> 1];
            if (i > N * 0.25) go[p[i]] = p[i - 1];
            if (i > N * 0.50) go[p[i]] = p[Rand() % 3 + 1];
            if (i > N * 0.75) go[p[i]] = p[i - 1 - Rand() % 5];
        }
    }
    gen_write();
}
void gen_bad(int N_) {
    N = N_;
    for (int i = 1; i <= N; i ++) {
        go[i] = i % N + 1;
        a[i] = N - i + 1;
        b[i] = i;
        c[i] = i < N ? 1e9 : 1;
    }
    gen_write();
}

int main() {
    sid = 1, pid = 0;
    for (int i = 1; i <= 5; i ++) gen_one(20, i);
    gen_bad(100000);

    sid = 2, pid = 0;
    for (int i = 1; i <= 5; i ++) gen_one(500, i);
    gen_bad(100000);

    sid = 3, pid = 0;
    for (int i = 1; i <= 5; i ++) gen_one(5000, i);
    gen_bad(100000);

    sid = 4, pid = 0;
    for (int i = 1; i <= 5; i ++) gen_one(100000, i);
    gen_bad(100000);
    
    sid = 5, pid = 0;
    gen_one(500000, 2);
    gen_one(500000, 2);

    sid = 6, pid = 0;
    for (int i = 1; i <= 5; i ++) gen_one(1000000, i);
    gen_bad(1000000);
    
    return 0;
}