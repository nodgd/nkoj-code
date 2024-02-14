#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x1085c);
int sid, pid;
char fn[1000];

const int MAX_N = 100000 + 5;
vector<int> d[MAX_N];

void gen_one(int N, string Ty) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    if (!sid) sprintf(fn, "gcd%d.in", pid);
    FILE *f = fopen(fn, "w");

    static pair<int,int> e[MAX_N];
    static int fath[MAX_N], deg[MAX_N], p[MAX_N];
    for (int i = 1; i <= N; i ++) {
        fath[i] = 0, deg[i] = 0, p[i] = i;
    }

    string ty = Ty;
    for (char &c: ty) c = 'A' <= c && c <= 'Z' ? c + 32 : c;

    for (int i = 2; i <= N; i ++) {
        int &j = fath[i];
        if (ty == "rand") {
            j = Rand() % (i - 1) + 1;
        } else if (ty == "line") {
            j = i - 1;
        } else if (ty == "3rnd") {
            do {
                j = Rand() % (i - 1) + 1;
            } while (deg[j] == 3);
        } else if (ty == "3bin") {
            j = i >> 1;
        } else if (ty == "3lng") {
            j = i - (i & 1) - 1;
        } else if (ty == "star") {
            j = 1;
        } else if (ty == "zhua") {
            j = Rand() % 233 ? i - 1 : 1;
        } else if (ty == "long") {
            j = i - 1 - Rand() % 6;
            j = max(j, 1);
        } else if (ty == "divi") {
            j = d[i].size() - 1;
            for (; j && Rand() % 3 == 0; j --);
            j = d[i][j];
        } else {
            assert(fprintf(stderr, "Ty=%s, ty=%s\n", Ty.c_str(), ty.c_str()) * 0);
        }
        assert(1 <= j && j <= i - 1);
        if (Ty[0] == '3') assert(deg[j] < 3);
        e[i - 1] = make_pair(i, j);
        deg[i] ++, deg[j] ++;
    }
    
    if (Ty.back() < 'a') {
        shuffle(p + 1, p + 1 + N, Rand);
        for (int i = 1; i < N; i ++) {
            e[i].first = p[e[i].first];
            e[i].second = p[e[i].second];
        }
        shuffle(e + 1, e + N, Rand);
    }

    fprintf(f, "%d\n", N);
    for (int i = 1; i < N; i ++) {
        fprintf(f, "%d %d\n", e[i].first, e[i].second);
    }
    fclose(f);
    int clk = clock();
    sprintf(fn, "std2.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    if (!sid) sprintf(fn, "std2.exe < gcd%d.in > gcd%d.ans", pid, pid);
    system(fn);
    clk = clock() - clk;
    fprintf(stderr, "sid=%d, pid=%d, Ty=%s, clk=%d\n", sid, pid, Ty.c_str(), clk);
}

int main() {
    for (int i = 1; i <= 1e5; i ++) {
        for (int j = i + i; j <= 1e5; j += i) {
            d[j].push_back(i);
        }
    }

    sid = 1, pid = 0;
    gen_one(3, "line");
    gen_one(10, "rand");
    gen_one(5000, "rand");
    gen_one(5000, "RAND");
    gen_one(5000, "line");
    gen_one(5000, "LINE");
    gen_one(5000, "3rnd");
    gen_one(5000, "3RND");
    gen_one(5000, "3bin");
    gen_one(5000, "3lng");
    gen_one(5000, "STAR");
    gen_one(5000, "zhua");
    gen_one(5000, "long");
    gen_one(5000, "divi");

    sid = 2, pid = 0;
    gen_one(3, "line");
    gen_one(10, "line");
    gen_one(1e5, "line");
    gen_one(1e5, "LINE");

    sid = 3, pid = 0;
    gen_one(3, "3rnd");
    gen_one(10, "3rnd");
    gen_one(1e5, "3rnd");
    gen_one(1e5, "3RND");
    gen_one(1e5, "3bin");
    gen_one(1e5, "3lng");

    sid = 4, pid = 0;
    gen_one(3, "rand");
    gen_one(10, "rand");
    gen_one(1e5, "rand");
    
    sid = 5, pid = 0;
    gen_one(1e5, "STAR");
    gen_one(1e5, "zhua");
    gen_one(1e5, "ZHUA");
    gen_one(1e5, "long");
    gen_one(1e5, "divi");

    sid = 0, pid = 4;
    gen_one(1e5, "line");
    gen_one(1e5, "3rnd");
    return 0;
}