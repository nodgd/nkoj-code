#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(7476);
FILE *f;
int SN;
vector<vector<pair<int,int>>> dt;

void gen_small() {
    int M = 5;
    vector<pair<int,int>> seg;
    for (int i = 1; i <= M; i ++) {
        for (int j = 1; j <= M; j ++) {
            if (i != j) seg.push_back(make_pair(i, j));
        }
    }
    shuffle(seg.begin(), seg.end(), Rand);
    int ns = seg.size();
    assert(ns == 20);

    int T = 1000;
    set<int> ss;
    for (int tid = 1; tid <= T; tid ++) {
        int N, s;
        do {
            N = Rand() % ns + 1;
            s = 0;
            for (int i = 0, j; i < N; i ++) {
                do {
                    j = Rand() % ns;
                } while (s >> j & 1);
                s |= 1 << j;
            }
        } while (ss.count(s));
        ss.insert(s);
        SN += N;
        vector<pair<int,int>> d;
        for (int i = 0; i < ns; i ++) {
            if (s >> i & 1) {
                d.push_back(seg[i]);
            }
        }
        dt.push_back(d);
    }
    fprintf(stderr, "gen_small: SN=%d\n", SN);
}
void gen_max_ans() {
    vector<pair<int,int>> d;
    int N = 3000;
    int M = 1e6;
    int x = Rand() % M + 1;
    for (int i = 1; i <= N; i ++) {
        int l, r;
        while (1) {
            l = Rand() % M + 1;
            r = Rand() % M + 1;
            if (l == r) continue;
            if (l < r && (x < l || x > r)) continue;
            if (l > r && (r < x && x < l)) continue;
            break;
        }
        d.push_back(make_pair(l, r));
    }
    dt.push_back(d);
    SN += N;
    fprintf(stderr, "gen_max_ans: SN=%d\n", SN);
}
void gen_min_ans(int k) {
    vector<pair<int,int>> d;
    int N = 3000;
    N = min(N, 24000 - SN);
    int M = 1e6;
    int len = 1ll * M * k / N;
    for (int i = 1; i <= N; i ++) {
        int l = Rand() % N + 1;
        int r = l + Rand() % len + 1;
        if (r > M) r -= M;
        d.push_back(make_pair(l, r));
    }
    dt.push_back(d);
    SN += N;
    fprintf(stderr, "gen_min_ans: SN=%d\n", SN);
}
void gen_rand() {
    vector<pair<int,int>> d;
    int N = 3000;
    int M = 1e6;
    for (int i = 1; i <= N; i ++) {
        int l, r;
        do {
            l = Rand() % M + 1;
            r = Rand() % M + 1;
        } while (l == r);
        d.push_back(make_pair(l, r));
    }
    dt.push_back(d);
    SN += N;
    fprintf(stderr, "gen_rand: SN=%d\n", SN);
}

int main() {
    gen_small();
    gen_max_ans();
    gen_min_ans(1);
    gen_min_ans(2);
    gen_rand();
    gen_min_ans(3);

    f = fopen("1.in", "w");
    fprintf(f, "%d\n", (int)dt.size());
    for (auto &d: dt) {
        fprintf(f, "%d\n", (int)d.size());
        for (auto &s: d) {
            fprintf(f, "%d %d\n", s.first, s.second);
        }
    }
    fclose(f);
    return 0;
}