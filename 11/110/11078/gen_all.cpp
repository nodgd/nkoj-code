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

    int Q = N * 2 + 1;
    Q = min(Q, 250000);
    fprintf(f, "%d %d\n", N, Q);
    set<int> s;
    for (int i = 1, x; i <= Q; i ++) {
        if (Q == N * 2 + 1) {
            x = i - 1;
        } else {
            do {
                x = Rand() % (N * 2 + 1);
            } while (s.count(x));
            s.insert(x);
        }
        fprintf(f, "%d%c", x, i < Q ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(5);
    gen_one(10);
    gen_one(100);
    gen_one(1000);
    gen_one(1e5);
    gen_one(1e7);
    return 0;
}