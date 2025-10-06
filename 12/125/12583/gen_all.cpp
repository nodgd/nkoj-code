#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(12583);
int pid;
char fn[1000];

const int MAX_N = 25000 + 5;

void gen_one(int N, string Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *fin = fopen(fn, "w");;

    int K = 4;
    int W = 1e6;
    static int w[10], bv[MAX_N];
    vector<int> b[4];

    set<int> sw;
    if (Ty == "A") {
        for (int i = 0; i < K; i ++) {
            do w[i] = Rand() % W + 1;
            while (sw.count(w[i]));
            sw.insert(w[i]);
        }
    } else if (Ty == "B") {
        for (int i = 0; i < K; i ++) {
            w[i] = W - Rand() % (W / 3);
            W /= 3;
        }
    } else if (Ty == "C") {
        for (int i = 0; i < K; i ++) {
            do w[i] = W - Rand() % (W / 3) + 1;
            while (sw.count(w[i]));
            sw.insert(w[i]);
        }
    } else if (Ty == "D") {
        w[0] = (W / 10) - Rand() % (W / 10);
        w[1] = (W / 10) + Rand() % (W / 10) + 1;
        w[2] = (W / 10) - Rand() % (W / 10) - 1;
        w[2] = W - w[2];
        w[3] = (W / 10) + Rand() % (W / 10);
        w[3] = W - w[3];
    }
    sort(w, w + K);

    if (pid % 5 == 1) {
        for (int i = 1; i <= N; i ++) {
            int x = Rand() % N + 1;
            int j = Rand() % K;
            b[j].push_back(x);
        }
    } else if (pid % 5 == 2) {
        for (int i= 1; i <= N; i ++) {
            int x = max(Rand() % N, Rand() % N) + 1;
            int j = Rand() % K;
            b[j].push_back(x);
        }
    } else if (pid % 5 == 3) {
        for (int i = 1; i <= N; i ++) {
            for (bv[i] = i; bv[i] < N && Rand() % 2; bv[i] ++);
        }
        for (int i = 1; i <= N; i += N / 25) {
            shuffle(bv + i, bv + i + N / 25, Rand);
        }
        for (int i = 1; i <= N; i ++) {
            b[(i - 1) % K].push_back(bv[i]);
        }
    } else if (pid % 5 == 4) {
        for (int i = 1; i <= N; i += 25) {
            int c[10] = {};
            for (int j = 1; j <= 25; j ++) {
                c[Rand() % K] ++;
            }
            for (int j = 0; j < K; j ++) {
                int x = i + Rand() % 10;
                for (; c[j] --; x = min(N, x + 1)) {
                    b[j].push_back(x);
                }
            }
        }

    } else if (pid % 5 == 0) {
        for (int i = 1; i <= N; i ++) {
            int j = K - 1, x = N;
            for (; j > 0 && Rand() % 20; j --);
            for (; x > 1 && Rand() % 2; x --);
            b[j].push_back(x);
        }
    }

    fprintf(fin, "%d %d\n", N, K);
    int sb = 0;
    for (int i = 0; i < K; i ++) {
        fprintf(fin, "%d%c", w[i], i + 1 < K ? ' ' : '\n');
        sb += b[i].size();
    }
    assert(sb == N);
    vector<pair<int,int>> vb;
    for (int i = 0; i < K; i ++) {
        for (int x: b[i]) {
            vb.push_back(make_pair(i + 1, x));
        }
    }
    shuffle(vb.begin(), vb.end(), Rand);
    for (auto t: vb) {
        fprintf(fin, "%d %d\n", t.first, t.second);
    }
    fclose(fin);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(25, "A");
    gen_one(25, "B");
    gen_one(25, "C");
    gen_one(25, "D");

    gen_one(400, "A");
    gen_one(400, "B");
    gen_one(400, "C");
    gen_one(400, "D");
    
    gen_one(5000, "A");
    gen_one(5000, "B");
    gen_one(5000, "C");
    gen_one(5000, "D");

    gen_one(12000, "A");
    gen_one(12000, "B");
    gen_one(12000, "C");
    gen_one(12000, "D");
    
    gen_one(25000, "A");
    gen_one(25000, "B");
    gen_one(25000, "C");
    gen_one(25000, "D");
}