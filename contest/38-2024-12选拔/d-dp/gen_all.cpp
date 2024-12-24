#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x202412);
int pid;
char fn[1000];

void gen_one(int Q, int N, int M) {
    sprintf(fn, "data/wire%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    vector<pair<int,int>> q;
    if (M == 0) M = 1e9;
    for (int n = 1; n <= N && n <= (M > 0 ? M : N); n ++) {
        q.push_back(make_pair(n, n));
    }
    for (int m = 1; m <= M; m ++) {
        for (int n = m + 1; n <= N; n ++) {
            q.push_back(make_pair(n, m));
        }
    }
    if (q.size() > Q) {
        reverse(q.begin(), q.end());
        shuffle(q.begin() + Q / 2, q.end(), Rand);
        q.resize(Q);
    } else {
        Q = q.size();
    }
    shuffle(q.begin(), q.end(), Rand);

    fprintf(f, "%d\n", Q);
    for (int i = 0; i < Q; i ++) {
        fprintf(f, "%d %d\n", q[i].first, q[i].second);
    }
    fclose(f);
    sprintf(fn, "my-1.exe < data/wire%d.in > data/wire%d.ans", pid, pid);
    system(fn);
}

int main() {
    gen_one(10, 8, 2);
    gen_one(10, 20, 2);
    gen_one(10, 50, 0);
    gen_one(10, 150, 2);
    gen_one(10, 150, 0);

    gen_one(1000, 150, 0);
    gen_one(1000, 500, -1);
    gen_one(1000, 500, 1);
    gen_one(10, 500, 0);
    gen_one(1000, 500, 0);
    return 0;    
}