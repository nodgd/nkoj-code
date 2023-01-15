#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x101d000);
int sid, pid;
char fn[100];

const int MAX_N = 200000 + 5;

int N, Q, L;
char mp[200];
int qlen[MAX_N], ql[MAX_N], qr[MAX_N];
string s, q[MAX_N];


void gen_write() {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    assert(s.size() == N && 1 <= N && N <= 1e5);
    for (char c: s) {
        assert('a' <= c && c <= 'z');
    }
    fprintf(f, "%s\n", s.c_str());
    assert(1 <= Q && Q <= 2e5);

    int S = 0;
    fprintf(f, "%d\n", Q);
    for (int i = 1; i <= Q; i ++) {
        assert(1 <= ql[i] && ql[i] <= qr[i] && qr[i] <= N);
        assert(1 <= q[i].size());
        for (char c: q[i]) {
            assert('a' <= c && c <= 'z');
        }
        S += q[i].size();
        fprintf(f, "%d %d %s\n", ql[i], qr[i], q[i].c_str());
    }
    assert(S <= 2e5);
    fclose(f);

    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}
void gen(int N_, int Q_, int L_, string s_ty, string q_ty = "") {
    N = N_, Q = Q_, L = L_;

    for (int i = 'a'; i <= 'z'; i ++) {
        mp[i] = i;
    }
    shuffle(mp + 'a', mp + 'z' + 1, Rand);

    if (s_ty == "1") {
        s.resize(N);
        char c = 'a';
        for (int i = 0; i < N; i ++) {
            if (Rand() % 20 == 0) c = 'b' - c + 'a';
            s[i] = mp[c];
            if (Rand() % 1000 == 0) s[i] = Rand() % 26 + 'a';
        }
    } else if (s_ty == "2" || s_ty == "3") {
        string a = "a", b = "b";
        while (a.size() < N) {
            string c = a, d = a;
            int cl = Rand() % 5 * 2 + 3;
            int dl = Rand() % 5 * 2 + 3;
            while (cl == dl) {
                dl = Rand() % 5 * 2 + 3;
            }
            for (int i = 2; i <= cl; i += 2) {
                c = c + b + a;
            }
            for (int i = 2; i <= dl; i += 2) {
                d = d + b + a;
            }
            a = c, b = d;
        }
        s.resize(N);
        for (int i = 0; i < N; i ++) {
            s[i] = mp[a[i]];
        }
        if (s_ty == "3") {
            for (int i = 1; i * i * i <= N; i ++) {
                int j = Rand() % N;
                s[j] = Rand() % 26 + 'a';
            }
        }
    }

    for (int i = 1; i <= Q; i ++) {
        qlen[i] = 1;
        q[i].clear();
    }
    for (int i = Q + 1; i <= L; i ++) {
        int j = Rand() % Q + 1;
        if (Rand() % 2 == 0) {
            j = Rand() % min(Q, 5) + 1;
        }
        qlen[j] ++;
    }
    if (q_ty == "=") {
        for (int i = 1; i <= Q; i ++) {
            qlen[i] = L / Q;
        }
    }
    for (int i = 1; i <= Q; i ++) {
        int l = Rand() % N;
        int r = Rand() % N;
        if (l > r) swap(l, r);
        if (Rand() % 20 == 0) {
            do {
                l = Rand() % N;
                r = l + Rand() % 10;
            } while (r >= N);
        }
        int s_ty = Rand() % 9 + 1;
        if (i <= 5 || s_ty <= 4) {
            int p = Rand() % N;
            q[i].resize(qlen[i]);
            for (int j = 0; j < qlen[i]; j ++) {
                q[i][j] = p + j < N ? s[p + j] : Rand() % 26 + 'a';
            }
        } else if (s_ty <= 8) {
            int p = Rand() % N;
            q[i].resize(qlen[i]);
            for (int j = 0; j < qlen[i]; j ++) {
                q[i][j] = p + j < N ? s[p + j] : Rand() % 26 + 'a';
            }
            p = Rand() % qlen[i];
            q[i][p] = Rand() % 26 + 'a';
        } else {
            q[i].resize(qlen[i]);
            for (int j = 0; j < qlen[i]; j ++) {
                q[i][j] = Rand() % 26 + 'a';
            }
        }
        ql[i] = l + 1, qr[i] = r + 1;
    }
    gen_write();
}

int main() {
    int n, l, q;

    sid = 1, pid = 0;
    n = 100, l = 200, q = l / 3;
    gen(n, q, l, "1");
    gen(n, q, l, "1");
    gen(n, q, l, "2");
    gen(n, q, l, "3");

    sid = 2, pid = 0;
    n = 1000, l = 2000, q = l / 3;
    gen(n, q, l, "1");
    gen(n, q, l, "1");
    gen(n, q, l, "2");
    gen(n, q, l, "3");

    sid = 3, pid = 0;
    n = 1e5, q = 5, l = 2e5;
    gen(n, q, l, "1");
    gen(n, q, l, "1");
    gen(n, q, l, "2");
    gen(n, q, l, "3");

    sid = 4, pid = 0;
    gen(n, 2, l, "1", "1");
    gen(n, 20, l, "1", "1");
    gen(n, 200, l, "1", "1");
    gen(n, 2000, l, "1", "1");
    gen(n, 20000, l, "1", "1");
    gen(n, 200000, l, "1", "1");
    gen(n, 20, l, "2", "1");
    gen(n, 20000, l, "2", "1");
    gen(n, 20, l, "3", "1");
    gen(n, 20000, l, "3", "1");

    sid = 5, pid = 0;
    n = 1e5, l = 2e5, q = l / 3;
    gen(n, q, l, "1");
    gen(n, q, l, "1");
    gen(n, q, l, "2");
    gen(n, q, l, "3");
    q = 5000;
    gen(n, q, l, "1");
    gen(n, q, l, "1");
    gen(n, q, l, "2");
    gen(n, q, l, "3");

    return 0;
}