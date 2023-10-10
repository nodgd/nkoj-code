#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(0x1081b);
int sid, pid;
char fn[1000];

const int MAX_N = 100000 + 5;

void gen_one(int N_, string Ty = "") {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    if (!sid) sprintf(fn, "data/bsgs%d.in", pid);
    FILE *f = fopen(fn, "w");

    int T = 5;
    int A = 1e9;
    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        int N = N_;
        static int a[MAX_N];
        for (; N > N_ / 2 && Rand() % 3 == 0; N --);
        fprintf(f, "%d\n", N);
        if (Ty == "a1a2") {
            for (int i = 1; i <= N; i ++) {
                a[i] = Rand() % (A + 1);
            }
            int k = min_element(a + 1, a + 1 + N) - a;
            swap(a[1], a[k]), a[2] = a[1];
        } else {
            for (int i = 1; i <= N; i ++) {
                a[i] = Rand() % (A * 2 + 1) - A;
            }
        }
        for (int i = 1; i <= N; i ++) {
            fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    if (!sid) sprintf(fn, "std.exe < data/bsgs%d.in > data/bsgs%d.ans", pid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(30);
    gen_one(30);
    gen_one(30);
    gen_one(30);
    gen_one(30);

    sid = 2, pid = 0;
    gen_one(60);
    gen_one(60);
    gen_one(60);
    gen_one(60);
    gen_one(60);

    sid = 3, pid = 0;
    gen_one(1000);
    gen_one(1000);

    sid = 4, pid = 0;
    gen_one(100000, "a1a2");
    gen_one(100000, "a1a2");

    sid = 5, pid = 0;
    gen_one(100000);
    gen_one(100000);


    sid = 0, pid = 1;
    gen_one(30);
    gen_one(100000, "a1a2");
    gen_one(100000);

    return 0;
}