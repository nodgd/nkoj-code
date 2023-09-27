#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(9856);
int pid;
char fn[1000];

const int MAX_N = 300000 + 5;

int a[MAX_N], p[MAX_N];

void gen_one(int T_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    int T = T_;
    int A = 1e6;
    int N, Q, K;

    static int N_[MAX_N], Q_[MAX_N];
    for (int i = 1; i <= T; i ++) N_[i] = Q_[i] = 2;
    for (int i = T * 2 + 1; i <= 3e5; i ++) {
        N_[Rand() % T + 1] ++;
        Q_[Rand() % T + 1] ++;
    }
    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        static int s[MAX_N], top, ls[MAX_N], rs[MAX_N];
        N = N_[tid], Q = Q_[tid];
        set<int> sa;
        for (int i = 1; i <= N; i ++) {
            do {
                a[i] = Rand() % A + 1;
            } while (sa.count(a[i]));
            sa.insert(a[i]);
            ls[i] = rs[i] = 0;
        }
        top = 0;
        for (int i = 1; i <= N; i ++) {
            int la = 0;
            for (; top && a[s[top]] < a[i]; top --) {
                rs[s[top]] = la, la = s[top];
            }
            ls[i] = la, s[++ top] = i;
        }
        for (int la = 0; top; top --) {
            rs[s[top]] = la, la = s[top];
        }
        priority_queue<pair<int,int>> pq;
        pq.push(make_pair((int)Rand(), s[1]));
        for (int i = N; i >= 1; i --) {
            assert(pq.size());
            int j = pq.top().second;
            pq.pop();
            p[j] = i;
            if (ls[j]) pq.push(make_pair((int)Rand(), ls[j]));
            if (rs[j]) pq.push(make_pair((int)Rand(), rs[j]));
        }
        assert(pq.empty());

        K = Rand() % (N - 1) + 2;
        if (pid >= 3) {
            K = Rand() % (N / 1000 - 1) + 2;
        }
        for (int i = 1; i <= K; i ++) {
            int j;
            do {
                j = Rand() % N + 1;
            } while (!a[j]);
            s[i] = a[j], a[j] = 0;
        }
        shuffle(s + 1, s + 1 + K, Rand);

        fprintf(f, "%d %d\n", N, Q);
        for (int i = 1; i <= N; i ++) {
            fprintf(f, "%d%c", p[i], i < N ? ' ' : '\n');
        }
        for (int i = 1; i <= N; i ++) {
            fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
        }
        for (int i = 1; i < K; i ++) {
            fprintf(f, "%d%c", s[i], i < N ? ' ' : '\n');
        }
        for (int i = 1; i <= Q; i ++) {
            int x = s[K];
            if (i > 1) {
                do {
                    x = Rand() % A + 1;
                } while (sa.count(x));
                sa.insert(x);
            }
            fprintf(f, "%d\n", x);
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(10000);
    gen_one(100);
    gen_one(10);
    gen_one(1);
    return 0;
}