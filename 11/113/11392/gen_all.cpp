#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11392);
int pid;
char fn[1000];

void gen_one(int N, int M, int Q) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    static vector<int> v4;
    if (v4.empty()) {
        for (int x = 1; x < 100; x ++) {
            for (int y = 1; x + y < 100; y ++) {
                for (int z = 1; x + y + z < 100; z ++) {
                    int w = 100 - x - y - z;
                    int t = x << 24 | y << 16 | z << 8 | w;
                    v4.push_back(t);
                }
            }
        }
    }

    auto gen4sum100 = [&] (int b[]) {
        int t = v4[Rand() % v4.size()];
        for (int i = 0; i < 4; i ++) {
            b[i] = t >> (i * 8) & 0xff;
        }
    };
    static int a[100000][5][4];
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < M; j ++) {
            gen4sum100(a[i][j]);
        }
    }
    
    fprintf(f, "%d %d\n", N, M);
    for (int k = 0; k < 4; k ++) {
        for (int i = 0; i < N; i ++) {
            for (int j = 0; j < M; j ++) {
                fprintf(f, "%d%c", a[i][j][k], j < M ? ' ' : '\n');
            }
        }
        fprintf(f, "\n");
    }
    fprintf(f, "%d\n", Q);
    for (int i = 1; i <= Q; i ++) {
        int op = Rand() % 2 + 1;
        if (op == 1) {
            int x, y, b[4];
            x = Rand() % N;
            y = Rand() % M;
            gen4sum100(b);
            fprintf(f, "%d %d %d %d %d %d %d\n", op, x, y, b[0], b[1], b[2], b[3]);
        } else {
            int sx, sy, tx, ty;
            do {
                sx = Rand() % N;
                sy = Rand() % M;
                tx = Rand() % N;
                ty = Rand() % M;
            } while (sx == tx && sy == ty);
            fprintf(f, "%d %d %d %d %d\n", op, sx, sy, tx, ty);
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(3e4, 3, 1e4);
    gen_one(3e4, 5, 1e4);
    gen_one(1e5, 3, 3e4);
    gen_one(1e5, 4, 3e4);
    gen_one(1e5, 5, 3e4);
}