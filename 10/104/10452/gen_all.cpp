#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x104d);
int sid, pid;
char fn[1000];

const int MAX_N = 200000 + 5;

int N, Q;
char s[MAX_N];

void gen_one(int N_, int Q_, int Ty = 0) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_, Q = Q_;
    printf("sid=%d,pid=%d,  N=%d,Q=%d,Ty=%d\n", sid, pid, N, Q, Ty);
    fprintf(f, "%d %d\n", N, Q);
    for (int i = 1; i <= N; i ++) {
        s[i] = Rand() % 2 + '0';
        if (Ty & 1) {
            s[i] = i % 2 + '0';
        }
    }
    if ((Ty & 4) && N == 2e5) {
        for (int i = 1; i <= N; i ++) {
            s[i] = '0';
        }
        for (int i = 1; i <= 100; i ++) {
            int j = Rand() % N + 1;
            s[j] = '1';
        }
    }
    s[N + 1] = 0;
    fprintf(f, "%s\n", s + 1);

    set<pair<int,int>> qs;
    for (int i = 1; i <= Q; i ++) {
        int l, r;
        l = Rand() % N + 1;
        r = Rand() % N + 1;
        if (l > r) swap(l, r);
        if (sid == 0) {
            do {
                l = Rand() % N + 1;
                r = Rand() % N + 1;
                if (l > r) swap(l, r);
            } while (qs.count(make_pair(l, r)));
            qs.insert(make_pair(l, r));
        } else if (Ty & 2) {
            do {
                l = Rand() % N + 1;
                r = l + Rand() % (20 + 1);
            } while (r > N);
        } else if ((Ty & 4) && N == 2e5) {
            do {
                l = Rand() % N + 1;
                r = l + Rand() % 2;
            } while (r > N);
        }
        fprintf(f, "%d %d\n", l, r);
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
    if (Ty & 4) {
        sprintf(fn, "data/%d-%02d.out", sid, pid);
        FILE *fout = fopen(fn, "r");
        long long sum = 0, x;
        for (int i = 1; i <= Q; i ++) {
            fscanf(fout, "%lld", &x);
            sum += x;
        }
        printf("    sum=%lld\n", sum);
        if (sum > 1.2e8) exit(-1);
        if (sum > 1e8) {
            pid --;
            gen_one(N_, Q_, Ty);
        }
    }
}

int main() {
    // sid = 0, pid = 0;
    // gen_one(5, 5);

    sid = 1, pid = 0;
    gen_one(20, 20);
    gen_one(20, 20);
    
    sid = 2, pid = 0;
    gen_one(2000, 2000);
    gen_one(2000, 2000, 1);

    sid = 3, pid = 0;
    gen_one(200000, 20);
    gen_one(200000, 20, 1);

    sid = 4, pid = 0;
    gen_one(40, 200000, 4);
    gen_one(400, 2500, 4);
    gen_one(4000, 25, 4);
    gen_one(200000, 5, 4);

    sid = 5, pid = 0;
    gen_one(2e5, 2e5, 2);
    gen_one(2e5, 2e5, 3);

    sid = 6, pid = 0;
    gen_one(2e5, 2e5);
    gen_one(2e5, 2e5, 1);
    return 0;
}