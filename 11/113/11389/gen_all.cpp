#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11389);
int pid;
char fn[1000];

const int MAX_N = 1000000 + 5; 

void gen_one(int N, int Q, int SQ, string Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    static char s[MAX_N], w[MAX_N];
    static int len[MAX_N];

    if (Ty == "aba") {
        string a = "a", b = "b", t;
        while (a.length() < N) {
            t = a + b;
            b = a;
            a = t;
        }
        for (int i = 0; i < N; i ++) s[i + 1] = a[i];
    } else {
        int ty = Ty == "aab" ? 20 : 2000;
        for (int i = 1; i <= N; i ++) {
            s[i] = Rand() % 26 + 'a';
            if (i > 1 && Rand() % ty) s[i] = s[i - 1];
            if (ty == 2000 && i > N - 123456) s[i] = s[i - 1];
        }
    }
    s[N + 1] = 0;
    assert(strlen(s + 1) == N);

    for (int i = 1; i <= Q; i ++) len[i] = 1;
    SQ -= Q;
    for (int i = 1; i <= SQ; i ++) {
        int j = Rand() % Q + 1;
        if (Rand() % 3 == 0) {
            j = Rand() % 10 + 1;
        }
        len[j] ++;
    }

    fprintf(f, "%d %d\n", N, Q);
    fprintf(f, "%s\n", s + 1);
    for (int qid = 1; qid <= Q; qid ++) {
        int n = len[qid];
        int m = Rand() % (n * 2) + 1;
        m = min(m, N - 1);
        int l = Rand() % (N - m) + 1;
        int r = l + m - 1;
        for (int i = 1; i <= min(n, m); i ++) w[i] = s[r + 1 - i];
        for (int i = m, j = n; i <= j; i ++, j --) {
            w[i] = Rand() % 26 + 'a';
            w[j] = w[i];
        }

        // if (Rand() % Q < 10) {
        //     int i = Rand() % n + 1;
        //     w[i] = Rand() % 26 + 'a';
        // }
        w[n + 1] = 0;
        assert(strlen(w + 1) == n);
        fprintf(f, "%s\n", w + 1);
    }

    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1e4, 1e3, 1e4, "aba");
    gen_one(1e4, 1e3, 1e4, "aab");
    gen_one(1e6, 1e5, 1e6, "aba");
    gen_one(1e6, 1e5, 1e6, "aab");
    gen_one(1e6, 1e5, 1e6, "aaa");
}