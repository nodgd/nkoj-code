#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11654);
int pid;
char fn[1000];

const int MAX_N = 200000 + 5;

void gen_one(int N_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    
    static map<int,int> go[MAX_N];
    static int p[MAX_N], c[MAX_N], s[MAX_N];
    int T = 2e5 / N_;
    int C = min(100, N_ / 3);

    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        int N = N_, M = N_;
        if (tid % 10 == 9) {
            N -= Rand() % (N_ / 10) + 1;
        } else if (tid % 10 == 0) {
            M -= Rand() % (N_ / 10) + 1;
        }
        for (int i = 0; i <= N; i ++) {
            go[i].clear();
        }
        // printf("tid=%d, N=%d, M=%d\n", tid, N, M);

        for (int i = 1; i <= N_; i ++) {
            int j = -1, t = -1;
            if (i < N_ * 0.2) {
                j = i - 1;
                t = 1;
            } else if (i < N_ * 0.4) {
                j = i - N_ * 0.2;
                t = 2;
            } else {
                while (1) {
                    if (i < N * 0.6) {
                        j = Rand() % (int)(N_ * 0.05);
                    } else {
                        j = Rand() % i;
                    }
                    t = Rand() % 5;
                    if (t <= 1) t = 2;
                    else if (t <= 3) t = Rand() % (C - 2) + 3;
                    else t = Rand() % (N - C) + C + 1;
                    if (t <= C && !go[0].count(t)) j = 0;
                    if (go[j].count(t)) continue;
                    break;
                }
            }
            assert(!go[j].count(t));
            assert(1 <= t && t <= N);
            go[j][t] = i;
            p[i] = j;
            c[i] = t;
        }
        // printf("[1] tid=%d\n", tid);
        for (int i = 1; i <= M; i ++) {
            s[i] = 1;
        }
        for (int i = 1; i <= min(C, M / 3); i ++) {
            int j, t;
            while (1) {
                j = Rand() % M + 1;
                if (j < N_ * 0.15) continue;
                if (s[j] != 1) continue;
                t = Rand() % 10;
                if (t <= 5) t = 2;
                else if (t <= 8) t = Rand() % (C - 2) + 3;
                else t = Rand() % (N - C) + C + 1;
                break;
            }
            s[j] = t;
        }
        // printf("[2] tid=%d\n", tid);

        static int ch[MAX_N];
        for (int i = 1; i <= N; i ++) ch[i] = i;
        shuffle(ch + 1, ch + 1 + N, Rand);
        for (int i = 0; i <= N; i ++) {
            go[i].clear();
        }
        for (int i = 1; i <= N; i ++) {
            assert(0 <= p[i] && p[i] < i);
            assert(1 <= c[i] && c[i] <= N);
            assert(1 <= ch[c[i]] && ch[c[i]] <= N);
            assert(!go[p[i]].count(ch[c[i]]));
            go[p[i]][ch[c[i]]] = i;
        }
        for (int i = 1; i <= M; i ++) {
            assert(1 <= s[i] && s[i] <= N);
            assert(1 <= ch[s[i]] && ch[s[i]] <= N);
        }
        fprintf(f, "%d %d\n", N, M);
        for (int i = 1; i <= N; i ++) {
            fprintf(f, "%d%c", p[i], i < N ? ' ' : '\n');
        }
        for (int i = 1; i <= N; i ++) {
            fprintf(f, "%d%c", ch[c[i]], i < N ? ' ' : '\n');
        }
        for (int i = 1; i <= M; i ++) {
            fprintf(f, "%d%c", ch[s[i]], i < N ? ' ' : '\n');
        }
    }
    fclose(f);
    sprintf(fn, "std1.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(20);
    gen_one(200);
    gen_one(2e4);
    gen_one(2e5);
    return 0;
}