#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x1080a);
int sid, pid;
char fn[1000];

const int MAX_N = 1000000 + 5;

void gen_one(int N, int M) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    
    if (pid != 5) {
        M -= Rand() % max(1, M / 50);
    }
    int A = 1e9;
    static int a[MAX_N];
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % A + 1;
    }
    if (pid == 1) {
        int i = max_element(a + 1, a + 1 + N) - a;
        swap(a[1], a[i]);
    } else if (pid == 2) {
        int i = max_element(a + 1, a + 1 + N) - a;
        swap(a[N], a[i]);
    } else if (pid == 4) {
        int t = *max_element(a + 1, a + 1 + N);
        for (int i = 1; i <= N * 0.3; i ++) {
            a[Rand() % N + 1] = t;
        }
    } else if (pid == 5) {
        for (int i = 1; i <= N; i ++) a[i] = A;
    }
    
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(10, 10);
    gen_one(10, 10);
    gen_one(10, 10);
    gen_one(10, 10);

    sid = 2, pid = 0;
    gen_one(1000, 1000);
    gen_one(1000, 1000);
    gen_one(1000, 1000);
    gen_one(1000, 1000);

    sid = 3, pid = 0;
    gen_one(1e5, 1e9);
    gen_one(1e5, 1e9);
    gen_one(1e5, 1e9);
    gen_one(1e5, 1e9);
    gen_one(1e5, 1e9);
    return 0;
}