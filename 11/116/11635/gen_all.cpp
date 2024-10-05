#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11635);
int pid;
char fn[1000];

const int MAX_N = 1000000 + 5;

void gen_one(int T) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    static int nn[MAX_N], a[MAX_N], b[MAX_N];
    for (int i = 1; i <= T; i ++) nn[i] = 1;
    for (int i = T + 1; i <= 5e5; i ++) nn[Rand() % T + 1] ++;

    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        int K = nn[tid], N, M, R, Ty;
        while (1) {
            N = Rand() % (K << 1) + 1;
            if (pid < 5 || pid > 6) break;
            if (pid == 5 && (~N & 1)) break;
            if (pid == 6 && (N & 1)) break;
        }
        M = K + K - N;
        R = 0;
        Ty = Rand() % 10 + 1;
        if (pid == 5 || pid == 6) Ty = 1;
        else if (pid == 7) Ty = 5;
        else if (pid == 8) Ty = 9;
        if (N & 1) {
            R = Rand() % (min(N, M) + 1 >> 1) << 1 | 1;
        }
        if (pid >= 5) {
            printf("tid=%d, N=%d, M=%d, R=%d, Ty=%d\n", tid, N, M, R, Ty);
        }

        vector<int> p;
        for (int i = 1; i <= K; i ++) p.push_back(i);
        shuffle(p.begin(), p.end(), Rand);
        for (int i = 0; i < N; i ++) a[i] = 0;
        for (int i = 0; i < M; i ++) b[i] = 0;
        if (Ty <= 8) {
            for (int i = 0; i < R; i ++) {
                a[N - R + i] = p.back();
                b[M - 1 - i] = p.back();
                p.pop_back();
            }
            assert(p.size() == K - R);
            shuffle(p.begin(), p.end(), Rand);
            for (int i = 0; i < K - R << 1; i += 2) {
                (i < N - R ? a[i] : b[i - N + R]) = p[i >> 1];
            }
            shuffle(p.begin(), p.end(), Rand);
            for (int i = 1; i < K - R << 1; i += 2) {
                (i < N - R ? a[i] : b[i - N + R]) = p[i >> 1];
            }
            if (Ty >= 5) {
                for (int k = 3; k >= 1; k --) {
                    int i = Rand() % (N + M);
                    int j = Rand() % (N + M);
                    int &x = i < N ? a[i] : b[i - N];
                    int &y = j < N ? a[j] : b[j - N];
                    swap(x, y);
                }
            }
        } else {
            for (int i = 0; i < K; i ++) p.push_back(p[i]);
            shuffle(p.begin(), p.end(), Rand);
            for (int i = 0; i < K << 1; i ++) {
                (i < N ? a[i] : b[i - N]) = p[i];
            }
        }

        map<int,int> cnt;
        fprintf(f, "%d %d\n", N, M);
        for (int i = 0; i < N; i ++) {
            assert(1 <= a[i] && a[i] <= K);
            assert(++ cnt[a[i]] <= 2);
            fprintf(f, "%d%c", a[i], i + 1 < N ? ' ' : '\n');
        }
        for (int i = 0; i < M; i ++) {
            assert(1 <= b[i] && b[i] <= K);
            assert(++ cnt[b[i]] <= 2);
            fprintf(f, "%d%c", b[i], i + 1 < M ? ' ' : '\n');
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1e5);
    gen_one(1e4);
    gen_one(1e3);
    gen_one(10);
    gen_one(1);
    gen_one(1);
    gen_one(1);
    gen_one(1);
}