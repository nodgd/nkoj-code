#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0xcf1804f);
int pid;
char fn[1000];

const int MAX_N = 100000 + 5;

int N, M, Q;
int fath[MAX_N];
pair<int,int> ea[MAX_N];
pair<int,int> eb[MAX_N];

int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}

void gen_one(int n) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = M = Q = n;

    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
    }
    for (int i = 1; i <= M; i ++) {
        int x, y;
        if (i < N) {
            if (pid == 5 || pid == 7) {
                x = i, y = i + 1;
                if (Rand() & 1) swap(x, y);
            } else {
                do {
                    x = Rand() % N + 1;
                    y = Rand() % N + 1;
                } while (get_fath(x) == get_fath(y));
            }
        } else {
            x = Rand() % N + 1;
            y = Rand() % N + 1;
        }
        fath[get_fath(x)] = get_fath(y);
        ea[i] = make_pair(x, y);
    }
    shuffle(ea + 1, ea + 1 + M, Rand);
    for (int i = 1; i <= Q; i ++) {
        int x = Rand() % N + 1;
        int y = Rand() % N + 1;
        eb[i] = make_pair(x, y);
    }

    fprintf(f, "%d %d %d\n", N, M, Q);
    for (int i = 1; i <= M; i ++) {
        fprintf(f, "%d %d\n", ea[i].first, ea[i].second);
    }
    for (int i = 1; i <= Q; i ++) {
        fprintf(f, "%d %d\n", eb[i].first, eb[i].second);
    }
    fclose(f);
}

int main() {
    gen_one(10);
    gen_one(100);
    gen_one(1000);
    gen_one(10000);
    gen_one(10000);
    gen_one(100000);
    gen_one(100000);
    return 0;
}