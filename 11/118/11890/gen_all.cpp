#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11890);
int sid, pid;
char fn[1000];

const int MAX_N = 5000 + 5;

void gen_one(int N, string Ty) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    static int a[MAX_N], b[MAX_N];
    if (Ty.back() == '+') {
        for (int i = 1; i <= N; i ++) a[i] = i;
        if (Ty[0] == 'V') {
            shuffle(a + 1, a + 1 + N, Rand);
            int x = Rand() % (N / 3) + 1 + N / 3;
            sort(a + 1, a + x + 1, greater<int>());
            sort(a + x + 1, a + N + 1);
        }
        for (int i = 1; i <= N * 2 - 10; i ++) {
            int l, r;
            do {
                l = Rand() % N + 1;
                r = Rand() % 5 + 1 + l;
            } while (r <= N);
            reverse(a + l, a + r + 1);
        }
    } else if (Ty == "bin") {
        queue<pair<int,int>> q;
        q.push(make_pair(1, N));
        for (int k = N; q.size(); k --) {
            int l = q.front().first, r = q.front().second, m;
            q.pop(), a[m = l + r >> 1] = k;
            if (l < m) q.push(make_pair(l, m - 1));
            if (m < r) q.push(make_pair(m + 1, r));
        }
    } else if (Ty == "rand") {
        for (int i = 1; i <= N; i ++) a[i] = i;
        shuffle(a + 1, a + 1 + N, Rand);
    } else {
        assert(0);
    }

    for (int i = 1; i <= N; i ++) {
        int l, r;
        for (l = i; l >= 1 && a[l] <= a[i]; l --);
        for (r = i; r <= N && a[r] <= a[i]; r ++);
        b[i] = min(r - i, i - l) - 1;
    }

    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", b[i], i < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(1, "/+");
    gen_one(2, "/+");
    gen_one(3, "/+");
    gen_one(3, "bin");

    gen_one(10, "/+");
    gen_one(10, "V+");
    gen_one(10, "bin");
    gen_one(10, "rand");

    sid = 2, pid = 0;
    gen_one(17, "/+");
    gen_one(17, "V+");
    gen_one(17, "bin");
    gen_one(17, "rand");
    gen_one(17, "rand");

    sid = 3, pid = 0;
    gen_one(500, "/+");
    gen_one(500, "V+");
    gen_one(500, "bin");
    gen_one(500, "rand");
    gen_one(500, "rand");

    sid = 4, pid = 0;
    gen_one(5000, "rand");
    gen_one(5000, "rand");

    sid = 5, pid = 0;
    gen_one(5000, "/+");
    gen_one(5000, "V+");
    gen_one(5000, "bin");
    gen_one(5000, "rand");
    gen_one(5000, "rand");
    return 0;
}