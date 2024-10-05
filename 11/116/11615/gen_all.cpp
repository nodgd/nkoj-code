#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11615);
int pid;
char fn[1000];

const int MAX_N = 100000 + 5;

int fath[MAX_N], p[MAX_N];
pair<int,int> ea[MAX_N], eb[MAX_N];

int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}

void gen_one(int NN, int MM) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int T = min(500000, 10000000 / MM) / NN;
    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        int N = NN, M = MM;
        if (tid % 3 == 0) {
            (Rand() & 1 ? N : M) -= Rand() % 10;
        }
        
        int M_ = 0;
        for (; Rand() % 3 && M_ + 1 < M; M_  ++);
        if (tid == 2 || tid == T - 1) M_ = M == 20 ? 15 : M / 2;
        printf("N=%d, M=%d, M_=%d\n", N, M, M_);
        for (int i = 1; i <= N; i ++) {
            fath[i] = i;
            p[i] = i;
        }
        for (int i = 1; i <= M - M_ - 1; i ++) {
            int x, y;
            do {
                x = Rand() % (M - M_) + 1;
                y = Rand() % (M - M_) + 1;
                if (pid == T - 1) {
                    x = i + 1;
                    y = i - Rand() % 2;
                    y = max(y, 1);
                }
            } while (get_fath(x) == get_fath(y));
            ea[i] = eb[i] = make_pair(x, y);
            fath[get_fath(x)] = get_fath(y);
        }
        for (int i = M - M_; i <= N - 1; i ++) {
            int x, y;
            do {
                x = Rand() % N + 1;
                y = Rand() % N + 1;
                if (pid == 4 && tid == T - 1) {
                    y = Rand() % 5 + 1;
                }
            } while (get_fath(x) == get_fath(y));
            ea[i] = make_pair(x, y);
            fath[get_fath(x)] = get_fath(y);
        }
        for (int i = M - M_; i <= M - 1; i ++) {
            int x, y;
            x = i + 1;
            y = Rand() % (x - 1) + 1;
            eb[i] = make_pair(x, y);
        }

        shuffle(p + 1, p + 1 + M, Rand);
        shuffle(eb + 1, eb + M, Rand);
        for (int i = 1; i <= M - 1; i ++) {
            int x = eb[i].first, y = eb[i].second;
            if (Rand() & 1) swap(x, y);
            eb[i] = make_pair(p[x], p[y]);
        }
        shuffle(p + 1, p + 1 + N, Rand);
        shuffle(ea + 1, ea + N, Rand);
        for (int i = 1; i <= N - 1; i ++) {
            int x = ea[i].first, y = ea[i].second;
            if (Rand() & 1) swap(x, y);
            ea[i] = make_pair(p[x], p[y]);
        }

        for (int i = 1; i <= N; i ++) fath[i] = i;
        fprintf(f, "%d\n", N);
        for (int i = 1; i <= N - 1; i ++) {
            assert(1 <= ea[i].first && ea[i].first <= N);
            assert(1 <= ea[i].second && ea[i].second <= N);
            int x = get_fath(ea[i].first);
            int y = get_fath(ea[i].second);
            assert(x != y);
            fath[x] = y;
            fprintf(f, "%d %d\n", ea[i].first, ea[i].second);
        }
        for (int i = 1; i <= N; i ++) fath[i] = i;
        fprintf(f, "%d\n", M);
        for (int i = 1; i <= M - 1; i ++) {
            assert(1 <= eb[i].first && eb[i].first <= N);
            assert(1 <= eb[i].second && eb[i].second <= N);
            int x = get_fath(eb[i].first);
            int y = get_fath(eb[i].second);
            assert(x != y);
            fath[x] = y;
            fprintf(f, "%d %d\n", eb[i].first, eb[i].second);
        }
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1000, 20);
    gen_one(10000, 60);
    gen_one(10000, 200);
    gen_one(100000, 20);
    gen_one(2000, 500);
    return 0;
}