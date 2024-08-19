#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x111c);
int pid;
char fn[1000];

const int MAX_T = 5000000 + 5;
const int MAX_N = 1000000 + 5;

void gen_one(int T, int N, string Ty = "") {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    

    int M = N;
    fprintf(f, "%d %d\n", N, M);

    static char s[MAX_T], ss[MAX_N];
    s[1] = 'b';
    for (int i = 1; i < 1 << 20; i *= 2) {
        for (int j = 1; j <= i; j ++) {
            s[i + j] = s[j] ^ 1;
        }
    }
    for (int i = T * 0.2 + 1; i <= T * 0.4; i ++) {
        s[i] = s[i - 8];
    }
    for (int i = T * 0.4 + 1; i <= T * 0.6; i ++) {
        s[i] = 'a' + Rand() % 26;
    }
    for (int i = T * 0.6 + 1; i <= T * 0.8; i ++) {
        s[i] = s[i - T / 5];
    }
    for (int i = T * 0.8 + 1; i <= T * 1.0; i ++) {
        s[i] = s[i - 1];
        if (Rand() % 10000 == 0) s[i] = 'a' + Rand() % 26;
    }
    assert(strlen(s + 1) == T);
    fprintf(f, "%s\n", s + 1);

    
    static int len[MAX_N];
    for (int i = 1; i <= N; i ++) {
        len[i] = 1;
    }
    for (int i = 1; i <= N; i ++) {
        int x = 1e9, y;
        if (Rand() % 2) x = Rand() % 5 + 1;
        for (int j = 1; j <= 10; j ++) {
            y = Rand() % N + 1, x = min(x, y);
        }
        len[x] ++;
    }
    for (int i = 1; i <= N; i ++) {
        if (1ll * i * i > N && Rand() % 10 == 0) {
            for (int j = 1; j <= len[i]; j ++) {
                ss[j] = 'a' + Rand() % 26;
            }
        } else {
            int l, r;
            do {
                l = Rand() % T + 1;
                if (i <= 5) l = Rand() % (T / 5) + (i - 1) * (T / 5) + 1;
                r = l + len[i] - 1;
            } while (r > T);
            for (int j = 1; j <= len[i]; j ++) {
                ss[j] = s[l - 1 + j];
            }
        }
        ss[len[i] + 1] = 0;
        assert(strlen(ss + 1) == len[i]);
        fprintf(f, "%s\n", ss + 1);
    }
    
    set<pair<int,int>> qs;
    for (int i = 1; i <= M; i ++) {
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
    gen_one(5e6, 5e5);
    gen_one(5e6, 5e5);
    return 0;
}