#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(12531);
int pid;
char fn[1000];

const int MAX_N = 100000 + 5;

void gen_one(int N, string Ty) {
    fprintf(stderr, "N=%d,Ty=%s\n", N, Ty.c_str());
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *fin = fopen(fn, "w");

    static int fath[MAX_N], val[MAX_N], hei[MAX_N];

    int V = 1e7;
    for (int i = 1; i <= N; i ++) {
        val[i] = Rand() % V + 1;
    }
    for (int i = 2, j; i <= N; i ++) {
        if (Ty == "line") j = i - 1;
        else if (Ty == "rand") j = Rand() % (i - 1) + 1;
        else if (Ty == "heap") j = i >> 1;
        else if (Ty == "high") j = i - 1 - Rand() % 5, j = max(j, 1);
        else if (Ty == "zhua") j = Rand() % 100 ? i - 1 : 1;
        else if (Ty == "star") j = Rand() % 3 ? 1 : i - 1;
        else if (Ty == "mix") {
            j = i >> 1;
            if (i > N * 0.25) j = i - 1;
            if (i > N * 0.50) j = i - 1 - Rand() % 1000, j = max(j, 1);
        }
        fath[i] = j;
    }

    fprintf(fin, "%d\n", N);
    for (int i = 2; i <= N; i ++) {
        fprintf(fin, "%d%c", fath[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        fprintf(fin, "%d%c", val[i], i < N ? ' ' : '\n');
    }
    fclose(fin);
}

int main() {
    gen_one(20, "rand");
    gen_one(4e3, "star");
    gen_one(4e3, "high");
    gen_one(4e3, "rand");
    
    gen_one(1e5, "line");
    gen_one(1e5, "rand");
    gen_one(1e5, "heap");
    gen_one(1e5, "high");
    gen_one(1e5, "zhua");
    gen_one(1e5, "star");
    gen_one(1e5, "mix");

    // for (int p = 1; p <= pid; p ++) {
    //     fprintf(stderr, "p=%d\n", p);
    //     sprintf(fn, "my-2.exe < data/%d.in > data/%d.out", p, p);
    //     system(fn);
    // }
    return 0;
}