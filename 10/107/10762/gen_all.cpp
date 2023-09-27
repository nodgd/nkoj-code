#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x107c);
int sid, pid;
char fn[1000];

const int MAX_N = 5000 + 5;

void gen_one(int N, string Ty) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    static pair<int,int> e[MAX_N];
    static int cnt[MAX_N];
    if (Ty == "10") {
        for (int i = 1; i < N; i ++) cnt[i] = 1;
        for (int i = 1; i <= 9; i ++) {
            int l, r;
            do {
                l = Rand() % (N - 1) + 1;
                r = Rand() % (N - 1) + 1;
            } while (l >= r || !cnt[r]);
            cnt[r] --, cnt[l] ++;
        }
    }
    int K = sqrt(N);
    for (int i = 2; i <= N; i ++) {
        int j = 0;
        if (Ty == "rand") {
            j = Rand() % (i - 1) + 1;
        } else if (Ty == "bin") {
            j = i >> 1;
        } else if (Ty == "long") {
            j = i - 1 - Rand() % 5, j = max(j, 1);
        } else if (Ty == "line") {
            j = i - 1;
        } else if (Ty == "star") {
            j = 1;
        } else if (Ty == "star2") {
            j = 2, j = min(j, i - 1);
        } else if (Ty == "zhua") {
            j = Rand() % K ? i - 1 : 1;
        } else if (Ty == "zhua2") {
            j = Rand() % K ? i - 1 : 2, j = min(j, i - 1);
        } else if (Ty == "mix1") {
            j = Rand() % K ? i - 1 : Rand() % (i - 1) + 1;
        } else if (Ty == "mix2") {
            j = i <= N * 0.2 ? i >> 1 : 
                i <= N * 0.9 ? Rand() % (int)(N * 0.2) + 1 :
                Rand() % (i - 1) + 1;
        } else if (Ty == "10") {
            do {
                j = Rand() % (i - 1) + 1;
            } while (!cnt[j]);
            cnt[j] --;
        }
        e[i - 1] = make_pair(j, i);
    }
    if (sid != 100) {
        shuffle(e + 1, e + N, Rand);
    }

    fprintf(f, "%d\n", N);
    for (int i = 1; i < N; i ++) {
        int x = e[i].first, y = e[i].second;
        if (sid != 100) {
            if (Rand() & 1) swap(x, y);
        }
        fprintf(f, "%d %d\n", x, y);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}


int main() {
    sid = 1, pid = 0;
    gen_one(2, "rand");
    gen_one(20, "rand");
    gen_one(19, "bin");
    gen_one(20, "bin");
    gen_one(20, "long");
    gen_one(20, "line");
    gen_one(20, "star");
    gen_one(20, "star2");
    gen_one(20, "zhua");
    gen_one(20, "zhua2");
    gen_one(20, "mix1");
    gen_one(20, "mix2");

    sid = 2, pid = 0;
    gen_one(200, "10");
    gen_one(200, "10");

    sid = 3, pid = 0;
    gen_one(127, "bin");

    sid = 4, pid = 0;
    gen_one(4095, "bin");

    sid = 5, pid = 0;
    gen_one(199, "bin");
    gen_one(200, "bin");

    sid = 6, pid = 0;
    gen_one(4999, "bin");
    gen_one(5000, "bin");

    sid = 7, pid = 0;
    gen_one(200, "10");
    gen_one(200, "rand");
    gen_one(200, "long");
    gen_one(200, "line");
    gen_one(200, "star");
    gen_one(200, "star2");
    gen_one(200, "zhua");
    gen_one(200, "zhua2");
    gen_one(200, "mix1");
    gen_one(200, "mix2");

    sid = 8, pid = 0;
    gen_one(5000, "10");
    gen_one(5000, "rand");
    gen_one(5000, "long");
    gen_one(5000, "line");
    gen_one(5000, "star");
    gen_one(5000, "star2");
    gen_one(5000, "zhua");
    gen_one(5000, "zhua2");
    gen_one(5000, "mix1");
    gen_one(5000, "mix2");


    sid = 100, pid = 0;
    gen_one(15, "bin");
    gen_one(15, "10");
    gen_one(200, "10");
    gen_one(5000, "rand");
}