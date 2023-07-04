#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10498);
int pid;
char fn[1000];

const int MAX_N = 200 + 5;

pair<int,int> e[MAX_N];

void gen_one(int N, string Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    for (int i = 2, j; i <= N; i ++) {
        if (Ty[0] == '1') {
            j = i - 1;
        } else if (Ty[0] == '2') {
            j = i >> 1;
        } else if (Ty[0] == '3') {
            j = Rand() % (i - 1) + 1;
        } else if (Ty[0] == '4') {
            j = i - 1 - Rand() % 5, j = max(j, 1);
        }
        e[i - 1] = make_pair(i, j);
    }
    shuffle(e + 1, e + N, Rand);

    static int p[MAX_N];
    for (int i = 1; i <= N; i ++) p[i] = i;
    shuffle(p + 1, p + 1 + N, Rand);
    int R = p[1];
    if (Ty[1] == '2') R = Rand() % N + 1;

    fprintf(f, "%d %d\n", N, R);
    for (int i = 1; i < N; i ++) {
        int x = e[i].first, y = e[i].second;
        if (Rand() & 1) swap(x, y);
        fprintf(f, "%d %d\n", p[x], p[y]);
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(200, "11");
    gen_one(200, "12");
    gen_one(200, "21");
    gen_one(200, "22");
    gen_one(200, "31");
    gen_one(200, "32");
    gen_one(200, "41");
    gen_one(200, "42");

    return 0;
}