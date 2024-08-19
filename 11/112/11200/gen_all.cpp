#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11200);
int pid;
char fn[1000];

const int MAX_N = 100000 + 5;

void gen_one(int N, int Ty = 0) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int Z = 26;
    static char s[MAX_N];
    if (Ty < 4) {   // 0,1,2,3
        Z = Ty & 1 ? 26 : 3;
        for (int i = 1; i <= N; i ++) {
            s[i] = 'a' + Rand() % Z;
            if (i > 1 && Rand() % 50) s[i] = s[i - 1];
        }
        if (Ty & 2) {
            for (int k = 1; k <= 50; k ++) {
                int l, r, p;
                do {
                    l = Rand() % N + 1; 
                    r = Rand() % N + 1;
                    p = Rand() % N + 1;
                } while (l > r || p + r - l > N);
                if (l < p) {
                    for (int i = l; i <= r; i ++) s[p + i - l] = s[i];
                } else {
                    for (int i = r; i >= l; i --) s[p + i - l] = s[i];
                }
            }
        }
    } else if (Ty < 8) {    // 4,5,6,7
        Z = 26;
        s[1] = 'a' + Rand() % Z;
        for (int i = 2; i <= N; i ++) s[i] = s[i - 1];
        do s[0] = 'a' + Rand() % Z; while (s[0] == s[1]);
        if (Ty & 1) s[1] = s[0];
        if (Ty & 2) s[N] = s[0];
    } else if (Ty == 8) {
        Z = 26;
        for (int i = 1; i <= N; i ++) {
            s[i] = 'a' + Rand() % Z;
            if (i > N / 2) s[i] = s[i - N / 2];
        }
    }
    s[N + 1] = 0;

    fprintf(f, "%s\n", s + 1);
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1e3, 2);
    gen_one(1e4, 3);
    gen_one(1e5, 0);
    gen_one(1e5, 1);
    gen_one(1e5, 2);
    gen_one(1e5, 3);
    gen_one(1e5, 4);
    gen_one(1e5, 5);
    gen_one(1e5, 6);
    gen_one(1e5, 7);
    gen_one(1e5, 8);
    return 0;
}