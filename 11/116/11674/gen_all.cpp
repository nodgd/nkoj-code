#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11674);
int pid;
char fn[1000];

const int MAX_N = 1000 + 5;

void gen_one(int N, int Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int T = Ty == 1 ? N * 7 :
            Ty == 2 ? N * 20 :
            Ty == 3 ? N * 12 :
            Ty == 4 ? N * 6 :
            -1;
    static int a[MAX_N * 3];
    for (int i = 1; i <= N; i ++) {
        a[i] = a[i + N] = a[i + N + N] = i;
    }
    if (Ty == 1) {
        shuffle(a + 1, a + 1 + N, Rand);
        shuffle(a + 1 + N, a + 1 + N + N, Rand);
        shuffle(a + 1 + N + N, a + 1 + N + N + N, Rand);
    } else {
        shuffle(a + 1, a + 1 + N + N + N, Rand);
    }

    fprintf(f, "%d %d\n", N, T);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d %d %d\n", a[i], a[i + N], a[i + N + N]);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1, 1);
    gen_one(2, 1);
    gen_one(3, 1);
    gen_one(10, 1);
    gen_one(1000, 1);

    gen_one(1, 2);
    gen_one(2, 2);
    gen_one(3, 2);
    gen_one(10, 2);
    gen_one(1000, 2);

    gen_one(1, 3);
    gen_one(2, 3);
    gen_one(3, 3);
    gen_one(10, 3);
    gen_one(1000, 3);
    
    gen_one(1, 4);
    gen_one(2, 4);
    gen_one(3, 4);
    gen_one(10, 4);
    gen_one(100, 4);
    gen_one(300, 4);
    gen_one(500, 4);
    gen_one(800, 4);
    gen_one(999, 4);
    gen_one(1000, 4);
    return 0;
}