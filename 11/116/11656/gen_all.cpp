#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(5283);
int pid;
char fn[1000];

const int MAX_N = 150000 + 5;
char s1[MAX_N], s2[MAX_N];

void gen_one(int N, string Ty = "") {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int Q = N;
    int W = 1e8;
    if (pid == 2) N -= Rand() % 10 + 1;
    if (pid == 3) Q -= Rand() % 10 + 1;

    s1[1] = 'b';
    for (int k = 1; k <= 32768; k <<= 1) {
        for (int i = 1; i <= k; i ++) {
            s1[k + i] = s1[i] ^ 1;
        }
    }
    string a = "c", b = "b", c;
    for (; a.size() < 1e5; c = a + b, a = b, b = c);
    for (int i = N / 3 + 1, j = 0; i <= N / 3 * 2; i ++, j ++) {
        s1[i] = a[j];
    }
    for (int i = N; i > N / 3 * 2; i --) {
        s1[i] = 'a' + Rand() % 26;
        if (i < N && Rand() % 1000) s1[i] = s1[i + 1];
    }
    s1[N + 1] = 0;

    s2[1] = 'b';
    for (int k = 1; k <= 32768; k <<= 1) {
        for (int i = 1; i <= k; i ++) {
            s2[k + i] = s2[i] ^ 1;
        }
    }
    for (int i = N / 3 + 1, j = 0; i <= N / 3 * 2; i ++, j ++) {
        s2[i] = b[j];
    }
    for (int i = N; i > N / 3 * 2; i --) {
        s2[i] = 'a' + Rand() % 26;
        if (i < N && Rand() % 1000) s2[i] = s2[i + 1];
    }
    s2[N + 1] = 0;
    
    for (int k = 1; k <= 5; k ++) {
        int l, r, p;
        do {
            l = Rand() % N + 1;
            r = Rand() % N + 1;
            if (l > r) swap(l, r);
            p = Rand() % N + 1;
        } while (p + r - l > N);
        for (int i = l; i <= r; i ++) s2[p ++] = s1[i];
    }
    for (int k = 1; k <= 100; k ++) {
        int l, r, p;
        do {
            l = Rand() % N + 1;
            if (Rand() % 5) l = 1;
            r = Rand() % N + 1;
            if (l > r) swap(l, r);
            p = Rand() % N + 1;
        } while (r - l + 1 > sqrt(N) || p + r - l > N);
        for (int i = l; i <= r; i ++) s2[p ++] = s1[i];
    }

    assert(strlen(s1 + 1) == N);
    assert(strlen(s2 + 1) == N);
    fprintf(f, "%d %d\n", N, Q);
    fprintf(f, "%s\n", s1 + 1);
    fprintf(f, "%s\n", s2 + 1);
    for (int i = 1; i <= N; i ++) {
        int w = Rand() % (W + 1);
        fprintf(f, "%d%c", w, i < N ? ' ' : '\n');
    }
    set<pair<int,int>> qs;
    for (int i = 1; i <= Q; i ++) {
        int l, r;
        do {
            l = Rand() % N + 1;
            r = Rand() % N + 1;
        } while (l > r || qs.count(make_pair(l, r)));
        qs.insert(make_pair(l, r));
        fprintf(f, "%d %d\n", l, r);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

void gen_extra(int N, int Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int Q = N;
    int W = 1e8;
    for (int i = 1; i <= N; i ++) {
        if (Ty == 1) {
            s1[i] = 'a';
            s2[i] = 'a';
            if (i > N * 0.4 && Rand() % 1000 == 0) s2[i] = 'b' + Rand() % 25;
            if (i > N * 0.7 && Rand() % 50 == 0)  s2[i] = 'b' + Rand() % 25;
        } else if (Ty == 2) {
            s1[i] = i % 3 ? 'a' : 'b';
            s2[i] = i % 3 ? 'a' : 'b';
            if (i > N * 0.4 && Rand() % 1000 == 0) s2[i] = 'c' + Rand() % 24;
            if (i > N * 0.7 && Rand() % 50 == 0)  s2[i] = 'c' + Rand() % 24;
        } else if (Ty == 3) {
            s1[i] = __builtin_popcount(i - 1) % 2 ? 'b' : 'a';
            s2[i] = s1[i];
        } else if (Ty == 4) {
            s1[i] = i <= N / 2 ? 'a' + Rand() % 26 : s1[i - N / 2];
            s2[i] = 'a' + Rand() % 26;
        }
    }
    if (Ty == 4) {
        for (int i = 1; i <= 1000; i ++) {
            int k = Rand() % (N / i) + 1;
            int p = Rand() % (N - k + 1) + 1;
            for (int j = 0; j < k; j ++) {
                s2[p + j] = s1[1 + j];
            }
        }
    }

    fprintf(f, "%d %d\n", N, Q);
    fprintf(f, "%s\n", s1 + 1);
    fprintf(f, "%s\n", s2 + 1);
    for (int i = 1; i <= N; i ++) {
        int w = Rand() % (W + 1);
        fprintf(f, "%d%c", w, i < N ? ' ' : '\n');
    }
    set<pair<int,int>> qs;
    for (int i = 1; i <= Q; i ++) {
        int l, r;
        do {
            l = Rand() % N + 1;
            r = Rand() % N + 1;
        } while (l > r || qs.count(make_pair(l, r)));
        qs.insert(make_pair(l, r));
        fprintf(f, "%d %d\n", l, r);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(300);
    gen_one(5000);
    gen_one(100000);
    gen_one(150000);

    gen_extra(150000, 1);
    gen_extra(150000, 2);
    gen_extra(150000, 3);
    gen_extra(150000, 4);
    
    
    return 0;
}