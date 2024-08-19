#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11324);
int pid;
char fn[1000];

void gen_one(int N, int Q, string Ty = "") {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    fprintf(f, "%d %d\n", N, Q);
    for (int i = 1; i <= Q; i ++) {
        int op = Rand() % 2 + 1;
        if (Ty == "sub3") op = i * 2 <= Q ? 1 : 2;
        int l, r, x;
        if (op == 1) {
            do {
                l = Rand() % N + 1;
                r = Rand() % N + 1;
            } while (l >= r);
            for (; Rand() % 3; ) {
                l = min(l, (int)(Rand() % N + 1));
                r = max(r, (int)(Rand() % N + 1));
            }
            fprintf(f, "%d %d %d\n", op, l, r);
        } else {
            int x = Rand() % N + 1;
            fprintf(f, "%d %d\n", op, x);
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(500, 500);
    gen_one(5000, 5000);
    gen_one(50000, 50000, "sub3");
    gen_one(50000, 50000);
    return 0;
}