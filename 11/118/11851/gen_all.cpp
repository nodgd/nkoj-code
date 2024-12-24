#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11851);
int pid;
char fn[1000];

void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N -= N & 3, N = max(N, 4);
    string s, t = "0100";
    while (s.length() < N) {
        int p = Rand() % ((int)s.length() + 1);
        s = s.substr(0, p) + t + s.substr(p);
    }
    int p = Rand() % 10000;
    for (int i = 0; i < N; i ++) {
        if (Rand() % 10000 < p) {
            s[i] = '?';
        }
    }
    if (pid % 3 == 0) {
        do {
            shuffle(s.begin(), s.end(), Rand);
        } while (s[0] == '1' || s[N - 2] == '1' || s[N - 1] == '1');
    }

    fprintf(f, "%d\n", N);
    fprintf(f, "%s\n", s.c_str());
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(4);
    gen_one(20);
    gen_one(40);
    gen_one(80);
    gen_one(160);

    gen_one(240);
    gen_one(280);
    gen_one(320);
    gen_one(440);
    gen_one(500);
}