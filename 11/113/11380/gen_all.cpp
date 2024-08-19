#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11379);
int sid, pid;
char fn[1000];

const int MAX_N = 200000 + 5;

void gen_one(int N, int C) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    static pair<int,int> a[MAX_N];
    if (pid == 1) {
        for (int i = 1; i <= N; i ++) {
            int x = Rand() % (C + 1);
            int y = Rand() % (C + 1);
            a[i] = make_pair(x, y);
        }
    } else {
        vector<pair<int,int>> b;
        int c = C / 2;
        for (int i = 0; i * 3 <= c; i ++) {
            b.emplace_back(c + i * 2, i);
            b.emplace_back(c - i * 2, i);
            b.emplace_back(c + i * 2, C - i);
            b.emplace_back(c - i * 2, C - i);
            b.emplace_back(i, c + i * 2);
            b.emplace_back(i, c - i * 2);
            b.emplace_back(C - i, c + i * 2);
            b.emplace_back(C - i, c - i * 2);
        }
        sort(b.begin(), b.end());
        b.resize(unique(b.begin(), b.end()) - b.begin());
        fprintf(stderr, "sid=%d, pid=%d, b.size=%d\n", sid, pid, (int)b.size());
        assert(b.size() >= N);
        shuffle(b.begin(), b.end(), Rand);
        for (int i = 1; i <= N; i ++) a[i] = b[i - 1];
    }

    fprintf(f, "%d %d\n", N, C);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d %d\n", a[i].first, a[i].second);
    }

    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}


int main() {
    sid = 1, pid = 0;
    gen_one(1, 200000);
    
    sid = 2, pid = 0;
    gen_one(4, 10);
    gen_one(4, 10);

    sid = 3, pid = 0;
    gen_one(300, 300);
    gen_one(300, 300);

    sid = 4, pid = 0;
    gen_one(50000, 1000);

    sid = 5, pid = 0;
    gen_one(1000, 200000);

    sid = 6, pid = 0;
    gen_one(50000, 200000);
    
    sid = 7, pid = 0;
    gen_one(200000, 200000);
    gen_one(200000, 200000);

    return 0;
}