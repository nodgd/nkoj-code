#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x2420);
int pid;
char fn[1000];

const int MAX_N = 1000000 + 5;

int N, M;
char a[MAX_N], b[MAX_N];

void gen_write() {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    a[N + 1] = 0;
    fprintf(f, "%s\n", a + 1);
    fprintf(f, "%d\n", M);
    fclose(f);
    sprintf(fn, "my-1.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}
void gen_some(int N_, int M_) {
    N = N_, M = M_;
    int L = (N - 1 + M) / M;
    printf("gen_some: N=%d, M=%d, L=%d\n", N, M, L);
    auto random_rotate = [] () {
        for (int i = 1; i <= N; i ++) {
            a[i + N] = a[i];
        }
        int d = Rand() % N + 1;
        for (int i = 1; i <= N; i ++) {
            a[i] = a[i + d];
        }
    };
    
    // 纯随机
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % 9 + '1';
    }
    gen_write();

    // 随机一些拼起来
    static int p[MAX_N];
    for (int i = 1; i <= L; i ++) {
        b[i] = Rand() % 9 + '1';
        if (i <= max(5.0, L * 0.1)) {
            b[i] = Rand() % 2 + '1';
        }
    }
    b[L + 1] = 0;
    int bh = 1;
    for (; b[bh] == '1'; bh ++);
    for (int i = 1; i <= M; i ++) {
        p[i] = i <= L * M - N ? L - 1 : L;
    }
    shuffle(p + 1, p + 1 + M, Rand);
    for (int i = 1, k = 0; i <= M; k += p[i], i ++) {
        for (int j = 1; j <= p[i]; j ++) {
            a[k + j] = b[j];
        }
        for (int j = p[i]; j >= 1; j --) {
            char c = Rand() % 9 + '1';
            if (bh <= L) {
                while (j == bh && c >= b[j]) {
                    c = Rand() % 9 + '1'; 
                }
            }
            a[k + j] = c;
            if (c < b[j]) break;
        }
    }
    random_rotate();
    gen_write();

    // 全1，再随机改一些
    for (int i = 1; i <= N; i ++) {
        a[i] = '1';
    }
    for (int i = 1, j; i <= N * 0.1; i ++) {
        do {
            j = Rand() % N + 1;
        } while (a[i] != '1');
        a[i] = Rand() % 8 + '2';
    }
    gen_write();
}


int main() {
    gen_some(5e5, 1);
    gen_some(5e5, 2);
    gen_some(5e5, 3);
    gen_some(5e5, 5);
    gen_some(5e5, 11);
    gen_some(5e5, 97);
    gen_some(5e5, 250);
    gen_some(5e5, 2345);
    gen_some(5e5, 31592);
    gen_some(5e5, 100000);
    gen_some(5e5, 114514);
    gen_some(5e5, 250000);
    gen_some(5e5, 439977);
    gen_some(5e5, 499999);
    gen_some(5e5, 500000);
    return 0;
}