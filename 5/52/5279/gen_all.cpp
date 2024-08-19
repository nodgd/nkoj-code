#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x111c);
int pid;
char fn[1000];

const int MAX_N = 300000 + 5;

void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    
    int Q = N;
    static char s[MAX_N];
    if (pid == 4 || pid == 5) {
        for (int i = 1; i <= N; i ++) {
            s[i] = 'a' + Rand() % 2;
        }
    } else if (pid == 9) {
        string a = "a", b = "b", c;
        while (b.size() < N) {
            c = a + b;
            a = b;
            b = c;
        }
        for (int i = 1; i <= N; i ++) {
            s[i] = b[i - 1];
        }
    } else if (pid == 10) {
        s[1] = 'a';
        int t = (int)'a' + (int)'b';
        for (int i = 2; i <= N; i ++) {
            s[i] = s[(i - 1 >> 1) + 1];
            if (i - 1  & 1) s[i] = t - s[i];
        }
    } else {
        int len = 1;
        for (int i = 1; i <= N; i ++) {
            s[i] = s[i - 1];
            if (i == 1 || -- len == 0) {
                s[i] = 'a' + Rand() % 2;
                for (len = 1; len < 1000 && Rand() % 8; len = len << 1 | Rand() % 2);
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
    for (int i = 1; i <= N; i ++) {
        s[i] = s[i] - 'a' + '0';
    }


    assert(strlen(s + 1) == N);
    fprintf(f, "%d %d\n", N, Q);
    fprintf(f, "%s\n", s + 1);
    int W = 1e9;
    if (pid == 2 || pid == 4 || pid == 6) W = 1;
    for (int i = 1; i <= N; i ++) {
        int w = Rand() % W + 1;
        fprintf(f, "%d%c", w, i < N ? ' ' : '\n');
    }
    set<pair<int,int>> qs;
    for (int i = 1; i <= Q; i ++) {
        int l, r;
        do {
            l = Rand() % N + 1;
            r = Rand() % N + 1;
            if (pid == 2 || pid == 3) r = N;
        } while (l > r || qs.count(make_pair(l, r)));
        qs.insert(make_pair(l, r));
        fprintf(f, "%d %d\n", l, r);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.ans", pid, pid);
    system(fn);
}

int main() {
    gen_one(1e4);
    gen_one(1e5);
    gen_one(1e5);
    gen_one(1e5);
    gen_one(1e5);
    gen_one(1e5);
    gen_one(1e5);

    gen_one(2e5);
    gen_one(2e5);
    gen_one(2e5);
    return 0;
}