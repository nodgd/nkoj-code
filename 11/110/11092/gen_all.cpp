#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11092);
int sid, pid;
char fn[1000];

const int MAX_N = 500 + 5;

void gen_one(int N, string Ty = "") {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    static int p[MAX_N];

    if (Ty == "p=0") {
        for (int i = 1; i <= N; i ++) p[i] = 0;
    } else if (Ty == "p=i") {
        for (int i = 1; i <= N; i ++) p[i] = i;
    } else if (Ty == "p=p") {
        int x = Rand() % N + 1;
        for (int i = 1; i <= N; i ++) p[i] = x;
        int j = Rand() % N + 1;
        do {
            p[j] = Rand() % N + 1;
        } while (p[j] == x);
    } else {
        for (int i = 1; i <= N; i ++) {
            p[i] = Rand() % N + 1;
            if (i > 5 && Rand() % 5 == 0) {
                p[i] = p[Rand() % (i - 1) + 1];
            } else if (Rand() % 4 == 0) {
                p[i] = 0;
            }
        }
    }

    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", p[i], i < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(6);
    gen_one(6, "p=p");
    gen_one(6, "p=0");

    sid = 2, pid = 0;
    gen_one(15);
    gen_one(15, "p=i");
    gen_one(15, "p=0");
    
    sid = 3, pid = 0;
    gen_one(100, "p=0");
    gen_one(300, "p=0");
    gen_one(500, "p=0");

    sid = 4, pid = 0;
    gen_one(100, "p=i");
    gen_one(300, "p=i");
    gen_one(500, "p=i");

    sid = 5, pid = 0;
    gen_one(50);
    gen_one(50, "p=p");
    gen_one(50, "p=0");

    sid = 6, pid = 0;
    gen_one(500);
    gen_one(500);
    gen_one(500, "p=p");
    gen_one(500, "p=i");
    gen_one(500, "p=0");
    
    return 0;
}