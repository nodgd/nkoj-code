#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x108aa);
int pid;
char fn[1000];

const int MAX_N = 200000 + 5;

void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int L = 1e9;
    static int a[MAX_N], b[MAX_N];
    set<int> s;
    for (int i = 1; i <= N; i ++) {
        do {
            a[i] = Rand() % (L + 1);
        } while (s.count(a[i]));
        s.insert(a[i]);
    }
    for (int i = 1; i <= N; i ++) {
        do {
            b[i] = Rand() % (L + 1);
        } while (s.count(b[i]));
        s.insert(b[i]);
    }

    sort(a + 1, a + 1 + N);
    sort(b + 1, b + 1 + N);
    if (N >= 20) {
        for (int i = 1; i <= N * 0.25; i ++) {
            int j = Rand() % (N / 4) + (N / 4) + 1;
            if (a[j] > b[j]) swap(a[j], b[j]);
        }
        for (int i = 1; i <= N * 0.25; i ++) {
            int j = Rand() % (N / 4) + (N / 2) + 1;
            if (a[j] < b[j]) swap(a[j], b[j]);
        }
    }
    sort(a + 1, a + 1 + N);
    sort(b + 1, b + 1 + N);

    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", b[i], i < N ? ' ' : '\n');
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(10);
    gen_one(20);
    gen_one(20);
    gen_one(200);
    gen_one(200);
    gen_one(2000);
    gen_one(2000);
    gen_one(200000);
    gen_one(200000);
    gen_one(200000);

    pid = 101;
    gen_one(20);
    
    return 0;
}