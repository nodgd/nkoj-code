#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x118c);
int sid, pid;
char fn[1000];

const int MAX_N = 200000 + 5;

void gen_one() {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *fout = fopen(fn, "w");

    int T, SN = 200000, Ty, fk, fm;
    static int f[MAX_N], Ty_la;
    vector<int> N_;
    if (sid == 1) {
        if (pid == 1) N_ = vector<int>({2, 3, 5});
        if (pid == 2) N_ = vector<int>({4, 6});
        if (pid >= 3) N_.push_back(10 - Rand() % 2);
    } else {
        if (sid == 5) SN = 500;
        if (sid == 6) SN = 3000;
        if (pid <= 4) {
            int n = 5 * pow(10, pid); // 50, 500, 5000, 50000
            for (int i = 1; SN >= 2; i --) {
                int N = min(SN, n);
                for (; N > 2 && Rand() % 4; N --);
                SN -= N;
                N_.push_back(N);
            }
        } else if (pid <= 8) {
            N_.push_back(SN - (pid & 1));
        }
    }
    T = N_.size();
    
    fprintf(fout, "%d\n", T);
    for (int tid = 0; tid < T; tid ++) {
        int N = N_[tid];
        Ty = (Ty_la + 7) % 8 + 2, Ty_la = Ty;
        if (sid == 2 || sid == 3 || sid == 4) Ty = sid;
        if (Ty == 4) {
            int l = pow(N, 1.0 / 3), r = pow(N, 2.0 / 3);
            do {
                fk = Rand() % (r - l + 1) + 1;
                fm = (N - 1) / fk;
            } while(!fk || !fm);
            N = fk * fm + 1;
        }
        for (int i = 2; i <= N; i ++) {
            if (Ty == 2) {
                f[i] = 1;
            } else if (Ty == 3) {
                f[i] = i >> 1;
            } else if (Ty == 4 || Ty == 5) {
                f[i] = max(1, i - fk);
            } else if (Ty == 6) {
                f[i] = Rand() % (i - 1) + 1;
            } else if (Ty == 7) {
                f[i] = i <= 10 ? i - 1 : Rand() % 10 + 1;
            } else if (Ty == 8) {
                f[i] = i - 1 - Rand() % 10, f[i] = max(f[i], 1);
            } else if (Ty == 9) {
                if (i <= N / 2) f[i] = Rand() % (i - 1) +  1;
                else if (i == N / 2 + 1) f[i] = 1;
                else f[i] = f[i - N / 2] + N / 2;
            }
        }
        fprintf(fout, "%d\n", N);
        for (int i = 2; i <= N; i ++) {
            assert(1 <= f[i] && f[i] < i);
            fprintf(fout, "%d%c", f[i], i < N ? ' ' : '\n');
        }
    }
    fclose(fout);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}


int main() {
    sid = 1, pid = 0;
    gen_one(), gen_one(), gen_one(), gen_one();

    sid = 2, pid = 0;
    gen_one(), gen_one(), gen_one(), gen_one();
    gen_one(), gen_one(), gen_one(), gen_one();

    sid = 3, pid = 0;
    gen_one(), gen_one(), gen_one(), gen_one();
    gen_one(), gen_one(), gen_one(), gen_one();

    sid = 4, pid = 0;
    gen_one(), gen_one(), gen_one(), gen_one();
    gen_one(), gen_one(), gen_one(), gen_one();

    sid = 5, pid = 0;
    gen_one(), gen_one(), pid ++, pid ++;
    gen_one(), gen_one(), gen_one(), gen_one();

    sid = 6, pid = 0;
    gen_one(), gen_one(), gen_one(), gen_one();
    gen_one(), gen_one(), gen_one(), gen_one();

    sid = 7, pid = 0;
    gen_one(), gen_one(), gen_one(), gen_one();
    gen_one(), gen_one(), gen_one(), gen_one();

    return 0;
}