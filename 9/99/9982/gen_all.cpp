#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x99c);
char fn[1000];
int sid, pid;

const int MAX_N = 1000000 + 5;

int N, L;
int siz[MAX_N];
string s[MAX_N];

void gen_write() {
    if (sid == 4 && N != 1) {
        return;
    }
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        assert((int)s[i].size() == siz[i]);
        fprintf(f, "%s\n", s[i].c_str());
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}
void gen_not(int N_) {
    fprintf(stderr, "gen_not\n");
    N = N_;
    int len = L;
    for (int i = 1; i <= N; i ++) {
        siz[i] = 2, len -= 2;
    }
    for (; len; len --) {
        int i = Rand() % N + 1;
        if (Rand() & 1) i = sqrt(i);
        siz[i] ++;
    }
    string t;
    for (int i = 1; i <= N; i ++) {
        do {
            s[i] = "";
            for (int j = 1; j <= siz[i]; j ++) {
                char c = 'a' + Rand() % 26;
                s[i].push_back(c);
            }
            t = s[i];
            reverse(t.begin(), t.end());
        } while (s[i] == t);
    }
    gen_write();
}
void gen_rand(int N_) {
    fprintf(stderr, "gen_rand\n");
    N = N_;
    int len = L;
    for (int i = 1; i <= N; i ++) {
        siz[i] = 1, len -= 1;
    }
    for (; len; len --) {
        int i = Rand() % N + 1;
        if (Rand() & 1) i = ceil(sqrt(i));
        siz[i] ++;
    }

    for (int i = 1; i <= N; i ++) {
        s[i] = "";
        for (int j = 0; j < siz[i]; j ++) {
            char c = 'a' + Rand() % 26;
            s[i].push_back(c);
        }
        assert((int)s[i].size() == siz[i]);
        int k = Rand() % 5;
        for (int j = 1; j <= k; j ++) {
            int l = Rand() % siz[i];
            int r = Rand() % siz[i];
            if (l > r) swap(l, r);
            for (; l < r; l ++, r --) {
                s[i][r] = s[i][l];
            }
        }
        assert((int)s[i].size() == siz[i]);
    }
    gen_write();
}
void gen_block(int N_) {
    fprintf(stderr, "gen_block\n");
    N = N_;
    int len = L;
    for (int i = 1; i <= N; i ++) {
        siz[i] = 1, len -= 1;
    }
    for (; len; len --) {
        int i = Rand() % N + 1;
        if (Rand() & 1) i = ceil(sqrt(i));
        siz[i] ++;
    }

    for (int i = 1; i <= N; i ++) {
        s[i] = "";
        int Z = 2;
        for (; Rand() & 3; Z ++);
        int B = Rand() % 100 + 10;
        B = min(B, siz[i]);
        for (int j = 0; j < siz[i]; j ++) {
            char c = 'a' + Rand() % Z;
            if (j && Rand() % B) c = s[i].back();
            s[i].push_back(c);
        }
        if (Rand() % N <= 2) {
            for (int l = 0, r = siz[i] - 1; l < r; l ++, r --) {
                s[i][r] = s[i][l];
            }
        }
    }
    gen_write();
}
void gen_same(int N_) {
    fprintf(stderr, "gen_same\n");
    N = N_;
    int len = L;
    for (int i = 1; i <= N; i ++) {
        siz[i] = 1, len -= 1;
    }
    for (; len; len --) {
        int i = Rand() % N + 1;
        if (Rand() & 1) i = ceil(sqrt(i));
        siz[i] ++;
    }

    for (int i = 1; i <= N; i ++) {
        s[i] = "";
        char c = 'a' + Rand() % 26;
        for (int j = 0; j < siz[i]; j ++) {
            s[i].push_back(c);
        }
    }
    gen_write();
}

int main() {
    for (sid = 1; sid <= 5; sid ++) {
        pid = 0;
        L = sid == 1 ? 30 :
            sid == 2 ? 100 :
            sid == 3 ? 5000 :
            1000000;
        if (sid == 1) {
            gen_not(1);
            gen_not(5);
        }
        int n = ceil(sqrt(L / 2));
        gen_rand(1);
        gen_rand(n);
        gen_rand(L / 3);
        gen_block(1);
        gen_block(n);
        gen_same(1);
        gen_same(n);
    }
    return 0;
}