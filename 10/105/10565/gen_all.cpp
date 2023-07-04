#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10565);
int sid, pid;
char fn[10000];

const int MAX_N = 1000000 + 5;

void gen_one(int N, string C) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    string a = "";
    if (C == "()") {
        while (a.size() < N) {
            if (a.size() == N - 1) {
                a += ")";
            } else if (a.size() < N / 2) {
                a += Rand() % 5 ? "()" : "(";
            } else {
                a += Rand() % 5 ? "()" : ")";
            }
        }
    } else {
        for (int i = 0; i < N; i ++) {
            int j = Rand() % (int)C.size();
            a.push_back(C[j]);
        }
    }

    fprintf(f, "%s\n", a.c_str());
    fclose(f);

    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(1e5 - Rand() % 10000, "?");
    gen_one(1e6 - Rand() % 10000, "?");
    gen_one(1e6, "?");

    sid = 2, pid = 0;
    gen_one(1e3, "()");
    gen_one(1e6, "()");

    sid = 3, pid = 0;
    gen_one(20, "()?");

    sid = 4, pid = 0;
    gen_one(5000, "()?");

    sid = 5, pid = 0;
    gen_one(2e5, "()?");

    sid = 6, pid = 0;
    gen_one(1e6, "(?");

    sid = 7, pid = 0;
    gen_one(1e6, "()?");
    return 0;
}