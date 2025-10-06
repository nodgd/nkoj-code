#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x122a0);
int sid, pid;
char fn[1000];

const int MAX_N = 100000 + 5;

void gen_one(int N, int Ty) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *fin = fopen(fn, "w");

    static int a[MAX_N], b[MAX_N], c[MAX_N];
    int Q = N;
    if (sid == 1 && pid == 1) N -= Rand() % 5 + 1;
    if (sid == 2 && pid == 2) Q -= Rand() % 5 + 1;
    
    if (Ty == 1) {
        for (int i = 1; i <= N; i ++) a[i] = b[i] = i;
        shuffle(a + 1, a + 1 + N, Rand);
        shuffle(b + 1, b + 1 + N, Rand);
    } else {
        for (int i = 1; i <= N; i ++) a[i] = i;
        shuffle(a + 1, a + 1 + N, Rand);
        for (int i = 1, j = 1; i <= N; i += j, j ++) {
            j = min(j, N - i + 1);
            for (int k = i; k < i + j; k ++) {
                c[a[k]] = a[k == i ? i + j - 1 : k - 1];
            }
        }
        shuffle(a + 1, a + 1 + N, Rand);
        if (Ty == 3) sort(a + 1, a + 1 + N);
        for (int i = 1; i <= N; i ++) b[a[i]] = c[i];
    }


    fprintf(fin, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(fin, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        fprintf(fin, "%d%c", b[i], i < N ? ' ' : '\n');
    }
    fprintf(fin, "%d\n", Q);
    for (int i = 1; i <= Q; i ++) {
        fprintf(fin, "%d\n", Rand() % 2 + 1);
    }
    fclose(fin);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(5000, 1);
    gen_one(5000, 2);

    sid = 2, pid = 0;
    gen_one(1e5, 3);

    sid = 3, pid = 0;
    gen_one(1e5, 1);
    gen_one(1e5, 2);

    return 0;
}