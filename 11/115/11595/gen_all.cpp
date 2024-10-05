#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11593);
int pid;
char fn[1000];

void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    
    string s, t[4] = {"ABCD", "BCD", "CD", "D"};
    for (int i = 1; i <= N; i ++) {
        int j = Rand() % 4;
        if (i == 1) j = 0;
        if (pid & 1) {
            s.push_back(t[j][0]);
        } else {
            s += t[j];
        }
    }
    assert(s.length() >= N);
    s.erase(N);
    assert(s.length() == N);
    fprintf(f, "%s", s.c_str());

    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(10);
    gen_one(10);
    gen_one(60);
    gen_one(60);
    gen_one(300);
    gen_one(300);
    gen_one(2000);
    gen_one(2000);
    return 0;
}