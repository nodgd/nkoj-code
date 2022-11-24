#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10007);
int sid, pid;
char fn[1000];

const int MAX_N = 20 + 5;
const int MAX_M = 200 + 5;

int N, M;
pair<int,int> e[MAX_M];
int evis[MAX_N][MAX_N];

void gen_write() {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    static int p[MAX_N];
    for (int i = 1; i <= N; i ++) p[i] = i;
    shuffle(p + 1, p + 1 + N, Rand);
    fprintf(f, "%d %d\n", N, M);
    shuffle(e + 1, e + N, Rand);
    if (M > N - 1) {
        shuffle(e + N, e + 1 + M, Rand);
    }
    for (int i = 1; i <= M; i ++) {
        int x = e[i].first, y = e[i].second;
        fprintf(f, "%d %d\n", p[x], p[y]);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}
void gen_one(int N_, int M_, string ty) {
    N = N_, M = M_;
    printf("N=%d,M=%d,ty=%s\n", N, M, ty.c_str());
    assert(2 <= N && N <= 20);
    assert(N - 1 <= M && M <= N * (N - 1) / 2);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            evis[i][j] = 0;
        }
    }
    for (int i = 1; i <= M; i ++) {
        int x, y;
        if (i < N) {
            x = i + 1;
            y = Rand() % i + 1;
            if (ty == "line") y = i;
            if (ty == "star") y = 1;
        } else {
            do {
                x = Rand() % N + 1;
                y = Rand() % N + 1;
            } while (x == y || evis[x][y]);
        }
        e[i] = make_pair(x, y);
        evis[x][y] = evis[y][x] = 1;
    }
    gen_write();
}
int main() {
    sid = 1, pid = 0;
    gen_one(2, 1, "");
    gen_one(5, 4, "");
    gen_one(20, 19, "");
    gen_one(20, 19, "line");

    sid = 2, pid = 0;
    gen_one(3, 2, "");
    gen_one(3, 3, "");
    gen_one(5, 10, "");
    gen_one(6, 10, "");
    gen_one(6, 10, "star");
    gen_one(7, 10, "");
    gen_one(8, 10, "line");
    gen_one(10, 10, "");
    gen_one(10, 10, "line");
    gen_one(11, 10, "");

    sid = 3, pid = 0;
    gen_one(2, 1, "");
    gen_one(4, 5, "");
    gen_one(4, 6, "star");
    gen_one(5, 8, "star");
    gen_one(5, 9, "");
    gen_one(5, 10, "");
    gen_one(5, 10, "line");

    sid = 4, pid = 0;
    gen_one(7, 20, "");
    gen_one(7, 20, "star");
    gen_one(7, 20, "line");
    gen_one(10, 20, "");
    gen_one(14, 20, "");
    gen_one(17, 20, "");
    gen_one(17, 20, "star");
    gen_one(17, 20, "line");
    gen_one(20, 20, "line");

    sid = 5, pid = 0;
    gen_one(8, 12, "");
    gen_one(8, 19, "");
    gen_one(8, 25, "");
    gen_one(8, 28, "");
    gen_one(12, 20, "");
    gen_one(12, 33, "");
    gen_one(12, 49, "");
    gen_one(12, 66, "");
    gen_one(12, 66, "star");
    gen_one(12, 66, "line");
    gen_one(15, 14, "");
    gen_one(15, 34, "");
    gen_one(15, 63, "");
    gen_one(15, 90, "");
    gen_one(15, 105, "");
    gen_one(15, 105, "line");
    gen_one(15, 105, "star");

    sid = 6, pid = 0;
    gen_one(20, 19, "");
    gen_one(20, 36, "");
    gen_one(20, 55, "");
    gen_one(20, 87, "");
    gen_one(20, 109, "");
    gen_one(20, 132, "");
    gen_one(20, 161, "");
    gen_one(20, 187, "");
    gen_one(20, 190, "");
    gen_one(20, 190, "line");
    gen_one(20, 190, "line");
    gen_one(20, 190, "star");
    gen_one(20, 190, "star");

    return 0;
}