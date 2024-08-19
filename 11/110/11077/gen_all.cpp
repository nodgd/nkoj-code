#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11077);
int pid;
char fn[1000];

const int MAX_N = 100000 + 5;

// 这道题，纯随机的数据就已经很强了
void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    static int a[MAX_N], b[MAX_N], c[MAX_N];
    for (int i = 1; i <= N; i ++) {
        a[i] = b[i] = c[i] = i;
    }
    shuffle(a + 1, a + 1 + N, Rand);
    shuffle(b + 1, b + 1 + N, Rand);
    shuffle(c + 1, c + 1 + N, Rand);
    
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d %d %d\n", a[i], b[i], c[i]);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(10);
    gen_one(100);
    gen_one(5000);
    gen_one(100000);
}