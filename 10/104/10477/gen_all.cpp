#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x10477);
int pid;
char fn[1000];

const int MAX_N = 100000 + 5;

int N, M;
vector<pair<int,int>> edge;

void gen_one(int N_, int Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_;
    int R = 1e9;
    edge.clear();
    if (Ty == 1) {
        // 一个大环
        for (int i = 1, x, y; i <= N; i ++) {
            x = i, y = i % (N >> 1) + 1;
            edge.push_back(make_pair(x, y));
        }
    } else if (Ty == 2) {
        // 全是小环
        for (N = 1; N < N_; ) {
            int n = Rand() % 5 + 2;
            n = min(n, N_ - N + 1);
            vector<int> p(n, 0);
            p[0] = N;
            if (N > N_ * 0.3) p[0] = N >> 1;
            if (N > N_ * 0.6) p[0] = Rand() % N + 1;
            for (int i = 1; i < n; i ++) p[i] = ++ N;
            shuffle(p.begin(), p.end(), Rand);
            for (int i = 0; i + 1 < n; i ++) {
                edge.push_back(make_pair(p[i], p[i + 1]));
            }
            if (n > 2) {
                edge.push_back(make_pair(p[0], p.back()));
            }

        }
    } else if (Ty == 3) {
        // 一堆根号大小的环
        int l = sqrt(N_ / 2), r = sqrt(N_ * 2);
        for (N = 1; N < N_; ) {
            int n = Rand() % (r - l + 1) + l;
            n = min(n, N_ - N + 1);
            vector<int> p(n, 0);
            p[0] = N;
            if (N > N_ * 0.3) p[0] = N >> 1;
            if (N > N_ * 0.6) p[0] = Rand() % N + 1;
            for (int i = 1; i < n; i ++) p[i] = ++ N;
            shuffle(p.begin(), p.end(), Rand);
            for (int i = 0; i + 1 < n; i ++) {
                edge.push_back(make_pair(p[i], p[i + 1]));
            }
            if (n > 2) {
                edge.push_back(make_pair(p[0], p.back()));
            }
        }
    } else if (Ty == 4) {
        // 少量大环 (N / 5)
        int l = N / 6, r = N / 5;
        for (N = 1; N < N_; ) {
            int n = Rand() % (r - l + 1) + l;
            n = min(n, N_ - N + 1);
            vector<int> p(n, 0);
            p[0] = N;
            if (N > N_ * 0.3) p[0] = N >> 1;
            if (N > N_ * 0.6) p[0] = Rand() % N + 1;
            for (int i = 1; i < n; i ++) p[i] = ++ N;
            shuffle(p.begin(), p.end(), Rand);
            for (int i = 0; i + 1 < n; i ++) {
                edge.push_back(make_pair(p[i], p[i + 1]));
            }
            if (n > 2) {
                edge.push_back(make_pair(p[0], p.back()));
            }
        }
    } else if (Ty == 5) {
        // 大小结合
        int l = N / 10, r = N / 8;
        int f = N_ == 1000 ? 20 : 2000;
        for (N = 1; N < N_; ) {
            int n;
            if (Rand() % f) {
                n = Rand() % 5 + 2;
            } else {
                n = Rand() % (r - l + 1) + l;
            }
            n = min(n, N_ - N + 1);
            vector<int> p(n, 0);
            p[0] = N;
            if (N > N_ * 0.3) p[0] = N >> 1;
            if (N > N_ * 0.6) p[0] = Rand() % N + 1;
            for (int i = 1; i < n; i ++) p[i] = ++ N;
            shuffle(p.begin(), p.end(), Rand);
            for (int i = 0; i + 1 < n; i ++) {
                edge.push_back(make_pair(p[i], p[i + 1]));
            }
            if (n > 2) {
                edge.push_back(make_pair(p[0], p.back()));
            }
        }
    }

    shuffle(edge.begin(), edge.end(), Rand);
    M = edge.size();
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int r = Rand() % (R + 1);
        fprintf(f, "%d%c", r, i < N ? ' ' : '\n');
    }
    for (int i = 0; i < M; i ++) {
        int x = edge[i].first, y = edge[i].second;
        if (Rand() & 1) swap(x, y);
        int l = Rand() % R + 1;
        int r = Rand() % R + 1;
        fprintf(f, "%d %d %d %d\n", x, y, l, r);
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1000, 1);
    gen_one(1000, 2);
    gen_one(1000, 3);
    gen_one(1000, 4);
    gen_one(1000, 5);

    gen_one(100000, 1);
    gen_one(100000, 2);
    gen_one(100000, 3);
    gen_one(100000, 4);
    gen_one(100000, 5);
    return 0;
}