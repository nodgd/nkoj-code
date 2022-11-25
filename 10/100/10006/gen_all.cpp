#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10006);
int sid, pid;
char fn[1000];

const int MAX_N = 4096 + 5;

int N, A;
int a[MAX_N];

void gen_write() {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d %d\n", N, a[0]);
    for (int i = 1; i < N; i ++) {
        fprintf(f, "%d%c", a[i], i + 1 < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}
void gen_one(int N_, int m, string ty) {
    N = N_;
    A = ty == "a10" ? 10 : 10000;
    m = min(m, N - 1);
    printf("N=%d,A=%d,m=%d,ty=%s\n", N, A, m, ty.c_str());
    if (ty == "eq") m = 0;
    static int vis[MAX_N];
    for (int i = 0; i < N; i ++) {
        a[i] = Rand() % A + 1;
        if (ty == "eq") a[i] = a[0];
        vis[i] = 0;
    }
    for (int i = 1, j; i <= m; i ++) {
        do {
            j = Rand() % (N - 1) + 1;
        } while (vis[j]);
        a[j] = (a[j] - 1) / 10 + 1;
        vis[j] = 1;
    }
    gen_write();
}

int main() {
    sid = 1, pid = 0;
    gen_one(2, 0, "");
    gen_one(2, 1, "");
    gen_one(4, 0, "");
    gen_one(4, 1, "");
    gen_one(4, 3, "");
    gen_one(8, 0, "");
    gen_one(8, 0, "");
    gen_one(8, 2, "");
    gen_one(8, 4, "");
    gen_one(8, 7, "");

    sid = 2, pid = 0;
    gen_one(2, 0, "eq");
    gen_one(8, 0, "eq");
    gen_one(128, 0, "eq");
    gen_one(1024, 0, "eq");
    gen_one(4096, 0, "eq");
    
    sid = 3, pid = 0;
    gen_one(2, 0, "a10");
    gen_one(2, 1, "a10");
    gen_one(8, 0, "a10");
    gen_one(8, 3, "a10");
    gen_one(8, 7, "a10");
    gen_one(128, 0, "a10");
    gen_one(128, 10, "a10");
    gen_one(128, 100, "a10");
    gen_one(4096, 0, "a10");
    gen_one(4096, 0, "a10");
    gen_one(4096, 20, "a10");
    gen_one(4096, 200, "a10");
    gen_one(4096, 2000, "a10");

    sid = 4, pid = 0;
    gen_one(16, 0, "");
    gen_one(16, 4, "");
    gen_one(16, 15, "");
    gen_one(128, 0, "");
    gen_one(128, 0, "");
    gen_one(128, 0, "");
    gen_one(128, 11, "");
    gen_one(128, 111, "");

    sid = 5, pid = 0;
    gen_one(32, 0, "");
    gen_one(32, 5, "");
    gen_one(32, 25, "");
    gen_one(256, 0, "");
    gen_one(256, 14, "");
    gen_one(256, 144, "");
    gen_one(4096, 0, "");
    gen_one(4096, 0, "");
    gen_one(4096, 0, "");
    gen_one(4096, 23, "");
    gen_one(4096, 234, "");
    gen_one(4096, 2345, "");
    gen_one(4096, 4095, "");
    gen_one(4096, 4095, "");
    return 0;
}