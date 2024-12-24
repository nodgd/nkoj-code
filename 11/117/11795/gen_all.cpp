#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11795);
int sid, pid;
char fn[1000];

void gen_one(int N, int M, string Ty = " ") {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    static char a[1 << 20], s[1 << 20];
    if (!a[0]) {
        a[0] = '0';
        for (int i = 0; i < 1 << 19; i ++) {
            a[i << 1] = a[i];
            a[i << 1 | 1] = a[i] ^ 1;
        }
    }

    for (int i = 0; i < N; i ++) {
        s[i] = '0' + Rand() % 2;
    }
    s[N] = 0;
    if (N > 20) {
        for (int k = 1; k * k <= N * 10; k ++) {
            int l, r, p;
            do {
                l = Rand() % N;
                r = Rand() % N;
                if (l > r) swap(l, r);
                p = Rand() % (1 << 20);
            } while (r - l + 1 > N * 0.1 || p - l + r >= 1 << 20);
            for (int i = l; i <= r; i ++) {
                s[i] = a[p - l + i];
            }
        }
    }
    if (Ty[0] == 'B') {
        if (pid == 1) {
            for (int i = 0; i < 8 && i < N; ) {
                int j = Rand() % N;
                if (s[j] != '?') s[j] = '?', i ++;
            }
        } else if (pid == 2) {
            int l = Rand() % (N - 7);
            for (int i = 0; i < 8; i ++) {
                s[l + i] = '?';
            }
        } else {
            int l = Rand() % (N - 15);
            for (int i = 0; i < 8; ) {
                int j = Rand() % 16;
                if (s[i + j] != '?') s[i + j] = '?', i ++;
            }
        }
    } else {
        int cc[9], c;
        for (int i = 0; i < 9; i ++) cc[i] = Rand() % (N / 3) + 1;
        nth_element(cc, cc + 4, cc + 9);
        c = cc[4] + N / 3 * (pid - 1);
        for (int i = 0; i < c && i < N; ) {
            int j = Rand() % N;
            if (s[j] != '?') s[j] = '?', i ++;
        }

    }
    assert(s[N] == 0);

    fprintf(f, "%d %d\n", N, M);
    fprintf(f, "%s\n", s);
    set<pair<int,int>> qs;
    for (int i = 1; i <= M; i ++) {
        int l, r;
        if (Ty[0] == 'A') {
            do {
                l = Rand() % N;
                r = l + Rand() % 15;
            } while (r >= N || qs.count(make_pair(l, r)));
        } else if (Ty.back() == 'C') {
            l = 0;
            r = Rand() % N;
            if (i <= N) r = N - i;
        } else {
            do {
                l = Rand() % N;
                r = Rand() % N;
                if (l > r) swap(l, r);
            } while (qs.count(make_pair(l, r)));
        }
        fprintf(f, "%d %d\n", l, r);
        qs.insert(make_pair(l, r));
        if (qs.size() == N * (N - 1ll) / 2) qs.clear();
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(15, 15, "A");
    gen_one(15, 15, "A");
    gen_one(15, 15, "A");


    sid = 2, pid = 0;
    gen_one(20, 200000);
    gen_one(20, 200000);
    gen_one(20, 200000);
    
    sid = 3, pid = 0;
    gen_one(50000, 200000, "A");
    gen_one(50000, 200000, "A");
    gen_one(50000, 200000, "A");
    
    sid = 4, pid = 0;
    gen_one(50000, 1, "BC");
    gen_one(50000, 1, "BC");
    gen_one(50000, 1, "BC");

    sid = 5, pid = 0;
    gen_one(50000, 1, "C");
    gen_one(50000, 1, "C");
    gen_one(50000, 1, "C");

    sid = 6, pid = 0;
    gen_one(500, 1000, "B");
    gen_one(500, 1000, "B");
    gen_one(500, 1000, "B");

    sid = 7, pid = 0;
    gen_one(1000, 2000, "BC");
    gen_one(1000, 2000, "BC");
    gen_one(1000, 2000, "BC");

    sid = 8, pid = 0;
    gen_one(5000, 100000, "C");
    gen_one(5000, 100000, "C");
    gen_one(5000, 100000, "C");

    sid = 9, pid = 0;
    gen_one(20000, 100000);
    gen_one(20000, 100000);
    gen_one(20000, 100000);
    
    sid = 10, pid = 0;
    gen_one(50000, 200000);
    gen_one(50000, 200000);
    gen_one(50000, 200000);
    
    return 0;
}