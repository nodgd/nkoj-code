#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x101e);
int sid, pid;
char fn[100];

const int MAX_N = 100000 + 5;

int N;
int fa[MAX_N], fw[MAX_N], a[MAX_N << 1];


void gen_write() {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    int n = N * 2 - 2;
    shuffle(a + 1, a + 1 + n, Rand);
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= n; i ++) {
        fprintf(f, "%d%c", a[i], i < n ? ' ' : '\n');
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

void gen_tree(int N_) {
    N = N_;
    for (int i = 2; i <= N; i ++) {
        fa[i] = Rand() % (i - 1) + 1;
        fw[i] = 0;
        for (int j = 1; j <= 10; j ++) {
            int t = Rand() % (N - 1) + 1;
            fw[i] = max(fw[i], t);
        }
    }
    for (int i = 2; i <= N; i ++) {
        a[i * 2 - 3] = fa[i];
        a[i * 2 - 2] = fw[i];
    }
    gen_write();
}
void gen_corner(int N_, int Ty) {
    N = N_;
    for (int i = 2; i <= N; i ++) {
        fa[i] = Ty == 1 ? 1 : i - 1;
        fw[i] = Ty == 1 ? 1 : N - 1;
    }
    for (int i = 2; i <= N; i ++) {
        a[i * 2 - 3] = fa[i];
        a[i * 2 - 2] = fw[i];
    }
    gen_write();
}
void gen_good(int N_) {
    N = N_;
    int K = sqrt(N);
    K = K + Rand() % (K >> 1) - Rand() % (K >> 1);
    int n = N * 2 - 2;
    for (int i = 1; i <= n; i ++) {
        a[i] = 0;
    }
    for (int i = 1, j; i <= K; i ++) {
        do {
            j = Rand() % (N - 1) + 1;
        } while (a[j]);
        a[j] = j;
    }
    int la = 1;
    for (int i = 1; i <= n; i ++) {
        if (a[i]) {
            la = i;
        } else {
            int l = la, r = min(N - 1, max(1, i - 1));
            assert(l <= r);
            a[i] = Rand() % (r - l + 1) + l;
        }
    }
    gen_write();
}
void gen_bad(int N_) {
    N = N_;
    int K = 1;
    for (; Rand() % 2 == 0; K ++);
    K = min(K, N - 1);
    int n = N * 2 - 2;
    for (int i = 1; i <= n; i ++) {
        a[i] = 0;
    }
    for (int i = 1, j; i <= K; i ++) {
        do {
            j = Rand() % (N - 1) + 1;
        } while (a[j]);
        a[j] = j + 1;
        for (; Rand() % 2 == 0; a[j] ++);
    }
    int la = 1;
    for (int i = 1; i <= n; i ++) {
        if (a[i]) {
            la = i;
        } else {
            int l = la, r = min(N - 1, max(1, i - 1));
            assert(l <= r);
            a[i] = Rand() % (r - l + 1) + l;
        }
    }
    gen_write();
}

int main() {
    sid = 1, pid = 0;
    gen_tree(2);
    gen_tree(3);
    gen_tree(4);
    gen_tree(9);
    gen_tree(9);
    gen_tree(10);
    gen_tree(10);
    gen_corner(2, 1);
    gen_corner(2, 2);
    gen_corner(10, 1);
    gen_corner(10, 2);
    gen_good(10);
    gen_good(10);
    gen_bad(10);
    gen_bad(10);
    
    sid = 2, pid = 0;
    gen_tree(20);
    gen_tree(200);
    gen_tree(1000);
    gen_tree(1000);
    gen_corner(1000, 1);
    gen_corner(1000, 2);
    gen_good(1000);
    gen_good(1000);
    gen_bad(1000);
    gen_bad(1000);

    sid = 3, pid = 0;
    gen_tree(5000);
    gen_tree(30000);
    gen_tree(100000);
    gen_tree(100000);
    gen_corner(100000, 1);
    gen_corner(100000, 2);
    gen_good(100000);
    gen_good(100000);
    gen_bad(100000);
    gen_bad(100000);

    sid = 0, pid = 0;
    Rand.seed(233);
    gen_tree(10);
    gen_tree(1000);
    gen_tree(100000);
    return 0;
}