#include <bits/stdc++.h>

using namespace std;

int sid, pid;
char fn[100];
mt19937 Rand(0xa);
const int MAX_N = 200000 + 5;

int N, A;
int a[MAX_N];

void gen_write() {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", N);
    shuffle(a + 1, a + 1 + N, Rand);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "my-1.exe < data/%d-%02d.in > data/%d-%02d.ans", sid, pid, sid, pid);
    system(fn);
    sprintf(fn, "data/%d-%02d.ans", sid, pid);
    f = fopen(fn, "r");
    int ans = 0;
    fscanf(f, "%d", &ans);
    fprintf(stderr, "sid=%d, pid=%d, ans=%d\n", sid, pid, ans);
    fclose(f);
}
void gen1() {
    set<int> sa;
    for (int i = 1; i <= N; i ++) {
        do {
            a[i] = Rand() % A + 1;
        } while (sa.count(a[i]));
        sa.insert(a[i]);
    }
    gen_write();
}
void gen2() {
    int t = A / N, x, y;
    do {
        x = Rand() % t + 1;
        y = Rand() % t + 1;
    } while (x == y || x < t * 0.3 || y < t * 0.3);
    int b = Rand() % min(x, y);
    set<int> sa;
    int nx = (A - b) / x, ny = (A - b) / y;
    int p = pid == 5 ? 1 :
            pid == 6 ? 10 :
            pid == 7 ? 50 :
            pid == 8 ? 90 :
            99;
    for (int i = 1; i <= N; i ++) {
        do {
            if (Rand() % 100 < p) {
                a[i] = Rand() % (nx + 1);
                a[i] = a[i] * x + b;
            } else {
                a[i] = Rand() % (ny + 1);
                a[i] = a[i] * y + b;
            }
        } while (sa.count(a[i]));
        sa.insert(a[i]);
    }
    gen_write();
}

int main() {
    for (sid = 1; sid <= 4; sid ++) {
        pid = 0;
        if (sid == 1) N = 200, A = 1000;
        if (sid == 2) N = 2000, A = 10000;
        if (sid == 3) N = 20000, A = 1e6;
        if (sid == 4) N = 200000, A = 1e9;
        for (int i = 1; i <= 5; i ++) gen1();
        for (int i = 1; i <= 5; i ++) gen2();
    }
    return 0;
}