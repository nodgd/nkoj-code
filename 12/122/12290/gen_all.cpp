#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x122c);
int sid, pid;
char fn[1000];

const int MAX_N = 200000 + 5;

int gen_one(int N, int M, int Ty) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *fin = fopen(fn, "w");

    int V = 0, Type = sid == 4 || sid == 5 ? 0 : 1;
    static int w[MAX_N], l[MAX_N], r[MAX_N], p[MAX_N];
    if (Ty % 10 == 1) {
        for (int i = 1; i <= N; i ++) {
            w[i] = Rand() % (M + M / 2) + 1;
            l[i] = Rand() % M + 1;
            r[i] = Rand() % M + 1;
            if (l[i] > r[i]) swap(l[i], r[i]);
        }
        sort(l + 1, l + M + 1);
        sort(r + 1, r + M + 1);
    } else if (2 <= Ty % 10 && Ty % 10 <= 4) {
        int d = Ty % 10 == 2 ? 5 :
                Ty % 10 == 3 ? 400 :
                30000;
        for (int i = 1; i <= N; i ++) {
            w[i] = Rand() % (M + M / 2) + 1;
            l[i] = i - Rand() % d;
            l[i] = min(max(l[i], 1), M);
            r[i] = i + Rand() % d;
            r[i] = min(max(r[i], 1), M);
            assert(l[i] <= r[i]);
        }
        sort(l + 1, l + 1 + M);
        sort(r + 1, r + 1 + M);
    } else if (Ty % 10 == 5) {
        for (int i = 1; i <= N; i ++) {
            w[i] = Rand() % max(4, M / 100) + 1;
            l[i] = min(Rand() % M + 1, Rand() % M + 1);
            r[i] = max(Rand() % M + 1, Rand() % M + 1);
            if (l[i] > r[i]) swap(l[i], r[i]);
        }
        sort(l + 1, l + 1 + M);
        sort(r + 1, r + 1 + M);
    } else if (Ty % 10 == 6) {
        for (int i = 1; i <= N; i ++) {
            if (i > 20) {
                int j = Rand() % (i - 1) + 1;
                w[i] = w[j];
                l[i] = l[j];
                r[i] = r[j];
            } else {
                l[i] = min(Rand() % M + 1, Rand() % M + 1);
                r[i] = max(Rand() % M + 1, Rand() % M + 1);
                if (l[i] > r[i]) swap(l[i], r[i]);
            }
        }
        sort(l + 1, l + 1 + M);
        sort(r + 1, r + 1 + M);
        for (int i = 1; i <= N; i ++) {
            if (i > 1 && l[i] == l[i - 1] && r[i] == r[i - 1]) {
                w[i] = w[i - 1];
            } else {
                w[i] = Rand() % max(4, M / 100) + 1;
            }
        }
    } else if (Ty % 10 == 7) {
        for (int i = 1; i <= N; i ++) {
            w[i] = 1;
            l[i] = 1;
            r[i] = M;
        }
    }

    auto check = [&] (int v) {
        static int x[MAX_N], y[MAX_N];
        struct Node {
            int i;
            Node(int i_) : i(i_) {}
            bool operator < (const Node &t) const {
                int fi = x[i] < y[i];
                int ft = x[t.i] < y[t.i];
                if (fi != ft) return fi < ft;
                if (fi) return r[i] > r[t.i] || r[i] == r[t.i] && i < t.i;
                return r[i] < r[t.i] || r[i] == r[t.i] && i < t.i;
            }
        };
        priority_queue<Node> pq;
        for (int i = 1; i <= N; i ++) {
            x[i] = w[i];
            y[i] = x[i] <= v ? v : INT_MAX / 2;
        }
        for (int j = 1, ir = 1; j <= M; j ++) {
            for (; ir <= N && l[ir] <= j; ir ++) {
                pq.push(Node(ir));
            }
            for (; pq.size() && r[pq.top().i] < j; pq.pop());
            if (pq.empty()) continue;
            int k = pq.top().i;
            pq.pop();
            x[k] ++;
            if (x[k] > y[k]) y[k] = INT_MAX / 2;
            pq.push(Node(k));
        }
        int res = 0;
        for (int i = 1; i <= N; i ++) {
            res += x[i] <= v;
        }
        return res;
    };
    int vmin = 0, vmax = 0;
    if (1) {
        int l, r, mid, res;
        for (l = 0, r = M * 3; l < r; res ? r = mid : l = mid + 1) {
            res = check(mid = l + r >> 1);
        }
        vmin = l;
        for (l = 0, r = M * 3; l < r; res == N ? r = mid - 1 : l = mid) {
            res = check(mid = l + r + 1 >> 1);
        }
        vmax = r;
    }
    if (Ty / 10 == 1) {
        V = vmin - 1;
    } else if (Ty / 10 == 2) {
        V = vmin;
    } else if (Ty / 10 == 3) {
        V = vmin + 1;
    } else if (Ty / 10 == 4) {
        V = vmin;
        for (int i = 1; i <= vmax - vmin; i ++) {
            V += Rand() % 2;
        }
    } else if (Ty / 10 == 5) {
        V = vmax;
    } else if (Ty / 10 == 6) {
        V = vmax + 1 + Rand() % M;
        V = min(V, (int)1e9);
    } else {
        fprintf(stderr, "Ty V error");
        exit(0);
    }
    int Ans = check(V), ans1 = 0, ans2 = -1;

    fprintf(fin, "%d %d %d %d\n", N, M, V, Type);
    for (int i = 1; i <= N; i ++) p[i] = i;
    shuffle(p + 1, p + 1 + N, Rand);
    for (int i = 1; i <= N; i ++) {
        fprintf(fin, "%d %d %d\n", w[p[i]], l[p[i]], r[p[i]]);
    }
    fclose(fin);

    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
    sprintf(fn, "data/%d-%02d.out", sid, pid);
    FILE *fout = fopen(fn, "r");
    fscanf(fout, "%d%d", &ans1, &ans2);
    fclose(fout);
    printf("sid=%d,pid=%d, vmin=%d,vmax=%d, Ans=%d,ans=%d,%d\n", sid, pid, vmin, vmax, Ans, ans1, ans2);
    fflush(stdout);
    assert(Ans == ans1);
    return ans2;
}

int main() {
    sid = 1, pid = 0;
    gen_one(8, 8, 11);
    gen_one(8, 8, 21);
    gen_one(8, 8, 31);
    gen_one(8, 8, 41);
    gen_one(8, 8, 51);
    gen_one(8, 8, 61);
    gen_one(8, 8, 32);
    gen_one(2, 8, 42);
    gen_one(2, 8, 41);
    while (gen_one(8, 8, 45) == 1) pid --;
    while (gen_one(8, 8, 46) == 1) pid --;
    while (gen_one(8, 8, 47) == 1) pid --;

    sid = 2, pid = 0;
    gen_one(15, 15, 11);
    gen_one(15, 15, 21);
    gen_one(15, 15, 31);
    gen_one(15, 15, 41);
    gen_one(15, 15, 51);
    gen_one(15, 15, 61);
    gen_one(15, 15, 32);
    gen_one(3, 15, 42);
    gen_one(3, 15, 41);
    while (gen_one(15, 15, 45) == 1) pid --;
    while (gen_one(15, 15, 46) == 1) pid --;
    while (gen_one(15, 15, 47) == 1) pid --;

    sid = 3, pid = 0;
    gen_one(20, 20, 11);
    gen_one(20, 20, 21);
    gen_one(20, 20, 31);
    gen_one(20, 20, 41);
    gen_one(20, 20, 51);
    gen_one(20, 20, 61);
    gen_one(20, 20, 32);
    gen_one(4, 20, 42);
    gen_one(4, 20, 41);
    while (gen_one(20, 20, 45) == 1) pid --;
    while (gen_one(20, 20, 46) == 1) pid --;
    while (gen_one(20, 20, 47) == 1) pid --;

    sid = 4, pid = 0;
    gen_one(2000, 2000, 11);
    gen_one(2000, 2000, 21);
    gen_one(2000, 2000, 31);
    gen_one(2000, 2000, 41);
    gen_one(2000, 2000, 51);
    gen_one(2000, 2000, 61);
    gen_one(2000, 2000, 32);
    gen_one(2000, 2000, 33);
    gen_one(4, 2000, 43);
    gen_one(6, 2000, 42);
    gen_one(9, 2000, 41);
    while (gen_one(2000, 2000, 45) == 1) pid --;
    while (gen_one(2000, 2000, 46) == 1) pid --;
    while (gen_one(2000, 2000, 47) == 1) pid --;

    sid = 5, pid = 0;
    gen_one(200000, 200000, 11);
    gen_one(200000, 200000, 21);
    gen_one(200000, 200000, 31);
    gen_one(200000, 200000, 41);
    gen_one(200000, 200000, 51);
    gen_one(200000, 200000, 61);
    gen_one(200000, 200000, 32);
    gen_one(200000, 200000, 33);
    gen_one(200000, 200000, 34);
    gen_one(5, 200000, 44);
    gen_one(10, 200000, 43);
    gen_one(15, 200000, 42);
    gen_one(20, 200000, 41);
    while (gen_one(200000, 200000, 45) == 1) pid --;
    while (gen_one(200000, 200000, 46) == 1) pid --;
    while (gen_one(200000, 200000, 47) == 1) pid --;

    sid = 6, pid = 0;
    gen_one(2000, 2000, 11);
    gen_one(2000, 2000, 21);
    gen_one(2000, 2000, 31);
    gen_one(2000, 2000, 41);
    gen_one(2000, 2000, 51);
    gen_one(2000, 2000, 61);
    gen_one(2000, 2000, 32);
    gen_one(2000, 2000, 33);
    gen_one(2, 2000, 43);
    gen_one(8, 2000, 42);
    gen_one(30, 2000, 41);
    // while (gen_one(2000, 2000, 45) == 1) pid --;
    while (gen_one(2000, 2000, 46) == 1) pid --;
    while (gen_one(2000, 2000, 47) == 1) pid --;

    sid = 7, pid = 0;
    gen_one(200000, 200000, 11);
    gen_one(200000, 200000, 21);
    gen_one(200000, 200000, 31);
    gen_one(200000, 200000, 41);
    gen_one(200000, 200000, 51);
    gen_one(200000, 200000, 61);
    gen_one(200000, 200000, 32);
    gen_one(200000, 200000, 33);
    gen_one(200000, 200000, 34);
    gen_one(5, 200000, 44);
    gen_one(10, 200000, 43);
    gen_one(15, 200000, 42);
    gen_one(20, 200000, 41);
    // while (gen_one(200000, 200000, 45) == 1) pid --;
    while (gen_one(200000, 200000, 46) == 1) pid --;
    while (gen_one(200000, 200000, 47) == 1) pid --;

    return 0;
}