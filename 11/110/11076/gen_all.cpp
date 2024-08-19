#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11077);
int pid;
char fn[1000];

const int MAX_N = 100000 + 5;

// 这道题，纯随机的数据就已经很强了
void gen_one(int N, int C = 1e5) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    vector<int> col;
    if (C == 2) {
        col.push_back(1);
        col.push_back(2);
    } else {
        set<int> s;
        for (int i = 1, x; i * i <= N * 3; i ++) {
            do {
                x = Rand() % C + 1;
            } while (s.count(x));
            s.insert(x);
        }
        for (int x: s) {
            col.push_back(x);
        }
    }
    fprintf(f, "%d\n", N);
    for (int k = 0; k < 2; k ++) {
        for (int i = 1; i <= N; i ++) {
            int x = Rand() % 100 < 60 ? col[Rand() % (int)col.size()] : Rand() % C + 1;
            fprintf(f, "%d%c", x, i < N ? ' ' : '\n');
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(10);
    gen_one(500);
    gen_one(1e5, 2);
    gen_one(1e5);
    return 0;
}