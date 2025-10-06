#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x125b);
int sid, pid;
char fn[10000];

void gen_one(int n, string Ty = "") {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *fin = fopen(fn, "w");

    string N;
    if (Ty == "") {
        int k = log2(n);
        for (int i = k; i >= 0; i --) {
            fprintf(fin, "%d", n >> i & 1);
        }
        fprintf(fin, "\n");
    } else {
        if (Ty == "A") {
            N += '1';
            for (int i = 1; i <= n; i ++) N += '0';
        } else {
            for (int i = 1; i <= n; i ++) {
                char c = '0' + Rand() % 2;
                N += i == 1 ? '1' : c;
            }
        }
        fprintf(fin, "%s\n", N.c_str());
    }

    fclose(fin);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(1);
    gen_one(2);
    gen_one(3);
    gen_one(4);
    gen_one(5);
    gen_one(6);
    gen_one(7);

    sid = 2, pid = 0;
    gen_one(62);
    gen_one(63);
    gen_one(64);
    gen_one(95);
    gen_one(96);
    gen_one(97);
    gen_one(113);
    gen_one(125);
    gen_one(127);

    sid = 3, pid = 0;
    gen_one(131072 - 10);
    gen_one(131072 - 3);
    gen_one(131072 - 1);
    gen_one(131072 + 0);
    gen_one(131072 + 1);
    gen_one(131072 + 2);
    gen_one(131072 + 5);
    gen_one(163261);
    gen_one(233333);
    gen_one(262144 - 10);
    gen_one(262144 - 1);

    sid = 4, pid = 0;
    gen_one(200 - 5, "A");
    gen_one(200 - 2, "A");
    gen_one(200 - 1, "A");

    sid = 5, pid = 0;
    gen_one(200 - 9, "B");
    gen_one(200 - 2, "B");
    gen_one(200 - 1, "B");

    sid = 6, pid = 0;
    gen_one(2000 - 5, "A");
    gen_one(2000 - 2, "A");
    gen_one(2000 - 1, "A");

    sid = 7, pid = 0;
    gen_one(2000 - 9, "B");
    gen_one(2000 - 2, "B");
    gen_one(2000 - 1, "B");

    sid = 8, pid = 0;
    gen_one(200000 - 5, "A");
    gen_one(200000 - 2, "A");
    gen_one(200000 - 1, "A");

    sid = 9, pid = 0;
    gen_one(200000 - 9, "B");
    gen_one(200000 - 2, "B");
    gen_one(200000 - 1, "B");

    return 0;
}