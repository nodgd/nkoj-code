#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11351);
int sid, pid;
char fn[1000];

void gen_one(int N_, int T) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    
    int W = 1e9;
    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        int N = 0;
        for (int i = 1; i <= N_ >> 1; i ++) {
            N = max(N, (int)(Rand() % N_ + 1));
        }
        fprintf(f, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            int w = Rand() % W + 1;
            fprintf(f, "%d%c", w, i < N ? ' ' : '\n');
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}
void gen_sub567(string Ty = "") {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    
    vector<int> n;
    if (sid == 5) {
        if (pid == 1) {
            for (int s3 = 5e7; ; ) {
                int N = pow(s3, 1.0 / 3) * 0.9;
                if (N == 0) break;
                n.push_back(N);
                s3 -= N * N * N;
            }
        } else if (pid == 2) {
            for (int i = 1; i <= 5e4; i ++) {
                n.push_back(10);
            }
        }
    } else {
        if (pid == 1) {
            for (int s2 = 1e8; ; ) {
                int N = pow(s2, 0.5) * 0.9;
                if (N == 0) break;
                n.push_back(N);
                s2 -= N * N;
            }
        } else if (pid == 2) {
            for (int i = 1; i <= 2500; i ++) {
                n.push_back(200);
            }
        }
    }
    if (1) {
        long long s1 = 0, s2 = 0, s3 = 0;
        for (int N: n) {
            s1 += 1ll * N;
            s2 += 1ll * N * N;
            s3 += 1ll * N * N * N;
        }
        assert(s1 <= 5e5);
        assert(s2 <= 1e8);
        if (sid == 5) assert(s3 <= 5e7);
    }

    
    int T = n.size();
    int W = 1e9;
    fprintf(f, "%d\n", T);
    for (int tid = 0; tid < T; tid ++) {
        int N = n[tid];
        int w0 = Rand() % W + 1;
        fprintf(f, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            int w = Rand() % W + 1;
            if (Ty == "w=w") w = w0;
            fprintf(f, "%d%c", w, i < N ? ' ' : '\n');
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(6, 5);

    sid = 2, pid = 0;
    gen_one(12, 5);

    sid = 3, pid = 0;
    gen_one(30, 5);
    
    sid = 4, pid = 0;
    gen_one(80, 5);

    sid = 5, pid = 0;
    gen_sub567();
    gen_sub567();

    sid = 6, pid = 0;
    gen_sub567("w=w");
    gen_sub567("w=w");
    
    sid = 7, pid = 0;
    gen_sub567();
    gen_sub567();
}