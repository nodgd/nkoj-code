#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11399);
int pid;
char fn[1000];

const int MAX_N = 1000000 + 5;

void gen_one(int N, int Z = 26) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    static int c[26 + 5];
    for (int i = 0; i < 26; i ++) c[i] = 0;
    if (Z == 26) {
        for (int i = 1, j = 0; i <= 6; i ++) {
            do {
                j = Rand() % 26;
            } while (c[j] == -1);
            c[j] = -1;
        }
    }
    for (int i = 1, j; i <= N; i ++) {
        do {
            j = min(Rand() % Z, Rand() % Z);
        } while (c[j] == -1);
        c[j] ++;
    }
    shuffle(c, c + Z, Rand);

    string s;
    for (int i = 0; i < 26; i ++) {
        for (int j = 0; j < c[i]; j ++) {
            s.push_back('a' + i);
        }
    }
    shuffle(s.begin(), s.end(), Rand);
    fprintf(f, "%s\n", s.c_str());

    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(10);
    gen_one(50, 3);
    gen_one(1000, 3);
    gen_one(1000, 10);
    gen_one(1000, 26);
    gen_one(1000, 1);
    gen_one(1000, 2);
    gen_one(1e6, 26);
    return 0;
}