#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11643);
int pid;
char fn[1000];

const int MAX_T = 10000 + 5;
const int MAX_N = 1000 + 5;

int kmax(int n) {
    return n * (n - 1) / 2 - (n - 1) / 2;
}

void gen_one(int N, int K) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int T = 0;
    static pair<int,int> d[MAX_T];
    if (N > 0) {
        d[T ++] = make_pair(N, K);
    } else {
        int sn2 = 4e6;
        for (int n = 1; ; n ++) {
            vector<int> vk;
            for (int k = 0; k <= n * (n - 1) / 2; k ++) {
                vk.push_back(k);
            }
            shuffle(vk.begin(), vk.end(), Rand);
            for (; vk.size(); vk.pop_back()) {
                int k = vk.back();
                if (n * n > sn2) break;
                d[T ++] = make_pair(n, k);
                sn2 -= n * n;
                if (T == 10000) break;
            }
            if (n * n > sn2 || T == 10000) break;
        }
        shuffle(d, d + T, Rand);
    }

    fprintf(f, "%d\n", T);
    for (int tid = 0; tid < T; tid ++) {
        int n = d[tid].first;
        int k = d[tid].second;
        assert(1 <= n && n <= 1000);
        assert(0 <= k && k <= n * (n - 1) / 2);
        fprintf(f, "%d %d\n", n, k);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(-1, -1);
    
    gen_one(1000, kmax(1000) - 10);
    gen_one(1000, kmax(1000) - 3);
    gen_one(1000, kmax(1000) - 2);
    gen_one(1000, kmax(1000) - 1);

    gen_one(1000, kmax(1000) + 0);
    gen_one(1000, kmax(1000) + 1);

    for (int i = 1; i <= 3; i ++) {
        int n = 1000 - Rand() % 100;
        int k = Rand() % (n * (n - 1) / 2 + 1);
        gen_one(n, k);
    }
    return 0;
}