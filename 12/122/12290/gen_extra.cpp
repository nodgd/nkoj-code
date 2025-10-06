#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x122c);
int sid, pid;
char fn[1000];

const int MAX_N = 200000 + 5;

int gen_one(int N) {
    sprintf(fn, "data/%d-%02d.in", sid, -- pid);
    FILE *fin = fopen(fn, "w");

    struct Player {
        int w, l, r;
    };
    static Player p[MAX_N];
    int M = 0;
    int V = 10;
    int Type = sid == 4 || sid == 5 ? 0 : 1;
    
    for (int i = 1; i <= N; ) {
        int n = Rand() % 8 + 2;
        if (sid < 6) for (n = 2; Rand() % 3 == 0; n ++);
        n = min(n, N - i + 1);
        if (N - i + 1 - n < 2) n = N - i + 1;
        int k = Rand() % (n - 1) + 1;
        int s = Rand() % 2;
        if (sid < 6) s = Rand() % 5 == 0;
        if (M + k + s * n <= N) {
            for (int j = i; j < i + n; j ++) {
                p[j] = {V - s, M + 1, M + k + s * n};
            }
            M += k + s * n;
            i += n;
        } else {
            for (int &j = i; j <= N; j ++) {
                p[j].w = V + Rand() % 10  - Rand() % 10;
                p[j].l = M + 1;
                p[j].r = N;
            }
            M = N;
        }
        assert(M <= N);
        // M = N;
    }
    shuffle(p + 1, p + 1 + N, Rand);

    fprintf(fin, "%d %d %d %d\n", N, M, V, Type);
    for (int i = 1; i <= N; i ++) {
        fprintf(fin, "%d %d %d\n", p[i].w, p[i].l, p[i].r);
    }
    fclose(fin);
    

    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
    sprintf(fn, "data/%d-%02d.out", sid, pid);
    FILE *fout = fopen(fn, "r");
    int ans1 = -1, ans2 = -1;
    fscanf(fout, "%d%d", &ans1, &ans2);
    fclose(fout);
    printf("sid=%d,pid=%d, ans=%d,%d\n", sid, pid, ans1, ans2);
    fflush(stdout);
    return ans2;
}


int gen_two(int N) {
    sprintf(fn, "data/%d-%02d.in", sid, -- pid);
    FILE *fin = fopen(fn, "w");

    int M = N;
    int Vmax = 1e9;
    int V = Rand() % Vmax + 1;
    int Type = sid == 4 || sid == 5 ? 0 : 1;

    fprintf(fin, "%d %d %d %d\n", N, M, V, Type);
    for (int i = 1; i <= N; i ++) {
        int w, l, r;
        // w = Rand() % Vmax + 1;
        w = V;
        l = i + 1 >> 1;
        r = l + M / 2;
        assert(1 <= l && l <= r && r <= M);
        fprintf(fin, "%d %d %d\n", w, l, r);
    }
    fclose(fin);
    

    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
    sprintf(fn, "data/%d-%02d.out", sid, pid);
    FILE *fout = fopen(fn, "r");
    int ans1 = -1, ans2 = -1;
    fscanf(fout, "%d%d", &ans1, &ans2);
    fclose(fout);
    printf("sid=%d,pid=%d, ans=%d,%d\n", sid, pid, ans1, ans2);
    fflush(stdout);
    return ans2;
}

int main() {
    sid = 7, pid = 100;
    gen_one(2e5);
    sid = 6, pid = 100;
    gen_one(2e3);
    sid = 3, pid = 100;
    gen_one(20);
    sid = 2, pid = 100;
    gen_one(15);
    sid = 1, pid = 100;
    gen_one(8);

    sid = 7, pid = 99;
    gen_two(2e5);
    sid = 6, pid = 99;
    gen_two(2e3);
    sid = 3, pid = 99;
    gen_two(20);
    sid = 2, pid = 99;
    gen_two(15);
    sid = 1, pid = 99;
    gen_two(8);


}