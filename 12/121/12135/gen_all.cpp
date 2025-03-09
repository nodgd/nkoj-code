#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(12135);
int pid;
char fn[1000];

const int MAX_N = 200000 + 5;

struct Segment {
    int l, r, w;
} a[MAX_N];

void gen_one(int N, int Q, int Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int W = 1e9;
    if (Ty == 1) {
        int A = 1e9;
        for (int i = 1; i <= N; i ++) {
            a[i].l = Rand() % A + 1;
            a[i].r = Rand() % A + 1;
            if (a[i].l > a[i].r) swap(a[i].l, a[i].r);
            a[i].w = Rand() % W + 1;
        }
    } else {
        int A = 1e9;
        for (int i = 1; i <= N / 2; i ++) {
            a[i].l = Rand() % (A / 100) + 1;
            do {
                a[i].r = Rand() % (A / 3) + 1;
            } while (a[i].r <= A / 100);
            do {
                a[i].w = A - a[i].r;
                a[i].w += Rand() % 200;
                a[i].w -= Rand() % 200;
            } while (a[i].w < 1 || a[i].w > A);
            if (i > N / 4) {
                a[i].w += N / 4 * 2000;
                a[i].l = A + 1 - a[i].l;
                a[i].r = A + 1 - a[i].r;
                swap(a[i].l, a[i].r);
            }
        }
        for (int i = N / 2 + 1; i <= N; i ++) {
            do {
                a[i].l = Rand() % A + 1;
                a[i].r = Rand() % A + 1;
                if (a[i].l > a[i].r) swap(a[i].l, a[i].r);
            } while (A / 100 >= a[i].r || a[i].l >= A - A / 100);
            a[i].w = Rand() % W + 1;
        }
    }

    vector<int> b;
    for (int i = 1; i <= N; i ++) {
        b.push_back(a[i].l);
        b.push_back(a[i].r);
    }
    sort(b.begin(), b.end());
    b.resize(unique(b.begin(), b.end()) - b.begin());
    for (int i = 1; i <= N; i ++) {
        a[i].l = lower_bound(b.begin(), b.end(), a[i].l) - b.begin() + 1;
        a[i].r = lower_bound(b.begin(), b.end(), a[i].r) - b.begin() + 1;
    }

    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i].w, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d %d\n", a[i].l, a[i].r);
        assert(1 <= a[i].l && a[i].l <= a[i].r && a[i].r <= N * 2);
    }
    fprintf(f, "%d\n", Q);
    set<pair<int,int>> qs;
    for (int i = 1; i <= Q; i ++) {
        int x, y;
        do {
            x = Rand() % N + 1;
            y = Rand() % N + 1;
            if (x > y) swap(x, y);
        } while (x == y || qs.count(make_pair(x, y)));
        qs.insert(make_pair(x, y));
        if (Rand() % 2) swap(x, y);
        fprintf(f, "%d %d\n", x, y);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(2e5, 2e5, 1);
    gen_one(2e5, 2e5, 2);
}