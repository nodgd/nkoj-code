#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10478);
int pid;
char fn[1000];

const int MAX_N = 120000 + 5;

int N, Q;
int h[MAX_N], hh[MAX_N];

struct Item {
    int l, r, k;
};

void gen_one(int N_, int Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    
    N = Q = N_;
    for (int i = 1; i <= N; i ++) h[i] = N + 1 -i;
    if (Ty == 2) {
        for (int j = 1; j <= 10; j += 2) {
            int L = N / 10 * (j - 1) + 1;
            int R = N / 10 * j;
            int l = Rand() % (R - L + 1) + L;
            int r = Rand() % (R - L + 1) + L;
            if (l > r) swap(l, r);
            int k = Rand() % (r - l + 1);
            for (int i = l; i <= r - k; i ++) hh[i + k] = h[i];
            for (int i = r - k + 1; i <= r; i ++) hh[i + k - (r - l + 1)] = h[i];
            for (int i = l; i <= r; i ++) h[i] = hh[i];
        }
    }
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        assert(1 <= h[i] && h[i] <= N && hh[h[i]] != -pid);
        hh[h[i]] = -pid;
        fprintf(f, "%d%c", h[i], i < N ? ' ' : '\n');
    }
    fprintf(f, "%d\n", Q);
    if (Ty == 1) {
        for (int i = 1; i <= Q; i ++) {
            int l = Rand() % N + 1;
            int r = Rand() % N + 1;
            if (l > r) swap(l, r);
            int k = Rand() % (r - l + 2);
            fprintf(f, "%d %d %d\n", l, r, k);
        }
    } else {
        stack<Item> s;
        for (int i = 1; i <= Q; i ++) {
            int l, r, k;
            if (s.size() > 15 || s.size() > 0 && Rand() % 2) {
                l = s.top().l;
                r = s.top().r;
                k = s.top().k;
                s.pop();
                k = (r - l + 1) - k;
            } else if (Rand() % 20) {
                int j = Rand() % 10 + 1;
                int L = N / 10 * (j - 1) + 1;
                int R = N / 10 * j;
                l = Rand() % (R - L + 1) + L;
                r = Rand() % (R - L + 1) + L;
                if (l > r) swap(l, r);
                k = Rand() % (r - l + 2);
                s.push((Item){l, r, k});
            } else {
                l = Rand() % N + 1;
                r = Rand() % N + 1;
                if (l > r) swap(l, r);
                k = Rand() % (r - l + 2);
                s.push((Item){l, r, k});
            }
            assert(1 <= l && l <= r && r <= N);
            assert(0 <= k && k <= r - l + 1);
            fprintf(f, "%d %d %d\n", l, r, k);
        }
    }
    fflush(f);

    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1200, 1);
    gen_one(1200, 2);

    gen_one(120000, 1);
    gen_one(120000, 2);

    return 0;
}