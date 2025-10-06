#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(12569);
int sid, pid;
char fn[1000];

void gen_one(int K) {
    sprintf(fn, "data/%d-%d.in", sid, ++ pid);
    FILE *fin = fopen(fn, "w");

    int op[3][3];
    for (int i = 0; i < 3; i ++) {
        for (int j = 0; j < 3; j ++) {
            if (sid == 1) {
                op[i][j] = (i + j) % 3;
            } else if (sid == 2) {
                op[i][j] = i && j ? 0 : i != 1 && j != 1 ? 1 : 2;
            } else if (sid == 3 || sid == 4) {
                op[i][j] = Rand() % 2;
                if (sid == 3 && i && j) op[i][j] = op[i][0] ^ op[0][j] ^ op[0][0];
            } else {
                op[i][j] = Rand() % 3;
            }
        }
    }

    int N = pow(3, K);
    int A = 10;
    assert(N % 3 == 0);
    for (int i = 0; i < 3; i ++) {
        for (int j = 0; j < 3; j ++) {
            fprintf(fin, "%d%c", op[i][j], j < 2 ? ' ' : '\n');
        }
    }
    fprintf(fin, "%d\n", K);
    for (int i = 0; i < N; i ++) {
        int x = Rand() % A + 1;
        fprintf(fin, "%d%c", x, i + 1 < N ? ' ' : '\n');
    }
    for (int i = 0; i < N; i ++) {
        int x = Rand() % A + 1;
        fprintf(fin, "%d%c", x, i + 1 < N ? ' ' : '\n');
    }

    fclose(fin);
    sprintf(fn, "std.exe < data/%d-%d.in > data/%d-%d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(1), gen_one(5), gen_one(10), gen_one(11);
    
    sid = 2, pid = 0;
    gen_one(2), gen_one(6), gen_one(10), gen_one(11);
    
    sid = 3, pid = 0;
    gen_one(3), gen_one(7), gen_one(10), gen_one(11);
    
    sid = 4, pid = 0;
    gen_one(4), gen_one(8), gen_one(10), gen_one(11);
    
    sid = 5, pid = 0;
    gen_one(1), gen_one(5), gen_one(8), gen_one(9);

    sid = 6, pid = 0;
    gen_one(10), gen_one(10);

    sid = 7, pid = 0;
    gen_one(11), gen_one(11);
}