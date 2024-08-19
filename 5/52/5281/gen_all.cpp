#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x111c);
int pid;
char fn[1000];

const int MAX_N = 400000 + 5;

void gen_one(int N, int M, int Q, string Ty = "") {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    
    static char s[MAX_N];
    if (Ty == "bc") {
        for (int i = 1; i <= N; i ++) {
            s[i] = 'b' + Rand() % 2;
        }
    } else if (pid == 1) {
        s[1] = 'b';
        int t = (int)'b' + (int)'c';
        for (int i = 2; i <= N; i ++) {
            s[i] = s[(i - 1 >> 1) + 1];
            if (i - 1  & 1) s[i] = t - s[i];
        }
    } else if (pid == 2) {
        string a = "c", b = "b", c;
        while (b.size() < N) {
            c = a + b;
            a = b;
            b = c;
        }
        for (int i = 1; i <= N; i ++) {
            s[i] = b[i - 1];
        }
    } else {
        int len = 1;
        for (int i = 1; i <= N; i ++) {
            s[i] = s[i - 1];
            if (i == 1 || -- len == 0) {
                s[i] = 'a' + Rand() % 26;
                for (len = 1; len < 400 && Rand() % 8; len = len << 1 | Rand() % 2);
            }
        }
        for (int k = 1; k <= 10; k ++) {
            int l, r, p;
            do {
                l = Rand() % N + 1;
                r = Rand() % N + 1;
                p = Rand() % N + 1;
            } while (l > r || l == p || p + r - l > N);
            if (p < l) {
                for (int i = l; i <= r; i ++) s[p ++] = s[i];
            } else {
                p += r - l;
                for (int i = r; i >= l; i --) s[p --] = s[i];
            }
        }
    }
    s[N + 1] = 0;

    assert(strlen(s + 1) == N);
    fprintf(f, "%d %d %d\n", N, M, Q);
    fprintf(f, "%s\n", s + 1);
    set<pair<int,int>> ts;
    for (int i = 1; i <= M; i ++) {
        int l, r;
        do {
            l = Rand() % N + 1;
            r = Rand() % N + 1;
            if (l > r) swap(l, r);
            int p = Rand() % (r - l + 1) + l;
            (Rand() % 2 ? l : r) = p;
        } while (l > r || ts.count(make_pair(l, r)));
        ts.insert(make_pair(l, r));
        fprintf(f, "%d %d\n", l, r);
    }
    set<pair<int,int>> qs;
    for (int i = 1; i <= Q; i ++) {
        int l, r;
        do {
            l = Rand() % N + 1;
            r = Rand() % N + 1;
        } while (l > r || qs.count(make_pair(l, r)));
        qs.insert(make_pair(l, r));
        fprintf(f, "%d %d\n", l, r);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.ans", pid, pid);
    system(fn);
}

int main() {
    gen_one(1e3, 1e3, 1e3);
    gen_one(5e4, 1e5, 5e4);
    gen_one(4e5, 1e6, 1e5, "bc");
    gen_one(4e5, 1e6, 1e5);
    return 0;
}