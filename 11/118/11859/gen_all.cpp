#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x118d);
int sid, pid;
char fn[1000];

const int MAX_N = 1000000 + 5;

void gen_one(int N, int Q) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    static int A, a[MAX_N];
    A = 1e9;

    if (N <= 10) {
        for (int i = 1; i <= N; i ++) {
            a[i] = Rand() % (A + 1);
            if (i >= 8) a[i] = a[Rand() % (i - 1) + 1];
        }
        shuffle(a + 1, a + 1 + N, Rand);
    } else {
        if (sid == 6) A = 10;
        for (int i = 1; i <= N; i ++) {
            a[i] = Rand() % (A + 1);
            if (i > 1 && Rand() % 100 == 0) a[i] = a[Rand() % (i - 1) + 1];
        }
        int n = N / 4;
        for (int i = 1; i <= n; i ++) {
            for (int j = 1; j * j * min(i, 100) <= N; j ++) {
                a[i] = max(a[i], (int)(Rand() % (A + 1)));
            }
        }
        sort(a + 1 + n, a + 1 + n * 2, greater<int>());
        for (int i = 1; i <= 10; i ++) {
            int l = Rand() % n + n * 2 + 1;
            int r = Rand() % n + n * 2 + 1;
            if (l > r) swap(l, r);
            if (Rand() % 3 == 0) {
                sort(a + l, a + r + 1);
            } else {
                sort(a + l, a + r + 1, greater<int>());
            }
        }
    }

    fprintf(f, "%d\n", sid);
    fprintf(f, "%d %d\n", N, Q);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    typedef tuple<int,int,int,int,int> tp5;
    set<tp5> qs;
    for (int i = 1; i <= Q; i ++) {
        int l, r, k, x, y;
        for (int j = 1; j <= 1e4; j ++) {
            do {
                l = Rand() % N + 1;
                r = Rand() % N + 1;
                if (i <= Q / 3) {
                    l = min(l, (int)(Rand() % N + 1));
                    l = min(l, (int)(Rand() % N + 1));
                    r = max(r, (int)(Rand() % N + 1));
                    r = max(r, (int)(Rand() % N + 1));
                }
            } while (l >= r);
            if (sid == 4) l = 1, r = N;
            k = Rand() % (r - l) + 1;
            if (sid == 5) k = Rand() % min(r - l, 10) + 1;
            do {
                x = Rand() % (r - l + 1) + 1;
                y = Rand() % (r - l + 1) + 1;
            } while (x > y);
            if (sid == 3) x = 1, y = r - l + 1 - k;
            tp5 t = make_tuple(l, r, k, x, y);
            if (!qs.count(t)) {
                qs.insert(t);
                break;
            }
        }
        assert(1 <= l && l < r && r <= N);
        assert(1 <= k && k <= r - l);
        assert(1 <= x && x <= y && y <= r - l + 1);
        fprintf(f, "%d %d %d %d %d\n", l, r, k, x, y);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}


int main() {
    sid = 1, pid = 0;
    gen_one(10, 5000);
    gen_one(10, 5000);

    sid = 2, pid = 0;
    gen_one(2e5, 5);
    gen_one(2e5, 5);

    sid = 3, pid = 0;
    gen_one(2e5, 2e5);

    sid = 4, pid = 0;
    gen_one(2e5, 2e5);

    sid = 5, pid = 0;
    gen_one(2e5, 2e5);

    sid = 6, pid = 0;
    gen_one(2e5, 2e5);

    sid = 7, pid = 0;
    gen_one(2e5, 2e5);

    sid = 8, pid = 0;
    gen_one(1e6, 5e5);

    return 0;
}