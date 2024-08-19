#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(5283);
int pid;
char fn[1000];

const int MAX_N = 100000 + 5;
char s1[MAX_N], s2[MAX_N];

void gen_one(int N, string Ty = "") {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");


    int N1 = N;
    int N2 = N;
    int Q = N;
    if (pid == 1) N1 -= Rand() % 10;
    if (pid == 2) N2 -= Rand() % 10;
    if (pid == 3) Q -= Rand() % 10;

    s1[1] = 'b';
    for (int k = 1; k <= 32768; k <<= 1) {
        for (int i = 1; i <= k; i ++) {
            s1[k + i] = s1[i] ^ 1;
        }
    }
    string a = "c", b = "b", c;
    for (; a.size() < 1e5; c = a + b, a = b, b = c);
    for (int i = N1 / 3 + 1, j = 0; i <= N1 / 3 * 2; i ++, j ++) {
        s1[i] = a[j];
    }
    for (int i = N1; i > N1 / 3 * 2; i --) {
        s1[i] = 'a' + Rand() % 26;
        if (i < N1 && Rand() % 1000) s1[i] = s1[i + 1];
    }
    s1[N1 + 1] = 0;

    s2[1] = 'b';
    for (int k = 1; k <= 32768; k <<= 1) {
        for (int i = 1; i <= k; i ++) {
            s2[k + i] = s2[i] ^ 1;
        }
    }
    for (int i = N2 / 3 + 1, j = 0; i <= N2 / 3 * 2; i ++, j ++) {
        s2[i] = b[j];
    }
    for (int i = N2; i > N2 / 3 * 2; i --) {
        s2[i] = 'a' + Rand() % 26;
        if (i < N2 && Rand() % 1000) s2[i] = s2[i + 1];
    }
    s2[N2 + 1] = 0;
    
    for (int k = 1; k <= 5; k ++) {
        int l, r, p;
        do {
            l = Rand() % N1 + 1;
            r = Rand() % N1 + 1;
            if (l > r) swap(l, r);
            p = Rand() % N2 + 1;
        } while (p + r - l > N2);
        for (int i = l; i <= r; i ++) s2[p ++] = s1[i];
    }
    for (int k = 1; k <= 100; k ++) {
        int l, r, p;
        do {
            l = Rand() % N1 + 1;
            r = Rand() % N1 + 1;
            if (l > r) swap(l, r);
            p = Rand() % N2 + 1;
        } while (r - l + 1 > sqrt(N1) || p + r - l > N2);
        for (int i = l; i <= r; i ++) s2[p ++] = s1[i];
    }

    assert(strlen(s1 + 1) == N1);
    assert(strlen(s2 + 1) == N2);
    fprintf(f, "%s\n", s1 + 1);
    fprintf(f, "%s\n", s2 + 1);
    fprintf(f, "%d\n", Q);
    set<pair<int,int>> qs;
    for (int i = 1; i <= Q; i ++) {
        int l, r;
        do {
            l = Rand() % N1 + 1;
            r = Rand() % N1 + 1;
            if (Ty == "l1") l = 1;
        } while (l > r || qs.count(make_pair(l, r)));
        qs.insert(make_pair(l, r));
        fprintf(f, "%d %d\n", l, r);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

void gen_sample(int N1, int N2, int Q) {
    FILE *f = fopen("data/s1.in", "w");

    for (int i = 1; i <= N1; i ++) {
        s1[i] = 'a' + Rand() % 2;
    }
    for (int i = 1; i <= N2; i ++) {
        s2[i] = 'a' + Rand() % 2;
    }
    s1[Rand() % N1 + 1] = 'c';
    s2[Rand() % N2 + 1] = 'c';
    
    s1[N1 + 1] = 0;
    s2[N2 + 1] = 0;

    fprintf(f, "%s\n", s1 + 1);
    fprintf(f, "%s\n", s2 + 1);
    fprintf(f, "%d\n", Q);
    set<pair<int,int>> qs;
    for (int i = 1; i <= Q; i ++) {
        int l, r;
        do {
            l = Rand() % N1 + 1;
            r = Rand() % N1 + 1;
        } while (l > r || qs.count(make_pair(l, r)));
        qs.insert(make_pair(l, r));
        fprintf(f, "%d %d\n", l, r);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/s1.in > data/s1.out");
    system(fn);
}

int main() {
    gen_one(300);
    gen_one(5000);
    gen_one(1e5, "l1");
    gen_one(1e5);

    gen_sample(5, 10, 6);
    return 0;
}