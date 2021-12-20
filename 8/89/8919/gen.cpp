#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

mt19937 Rand;
int N;
string s[MAX_N];

void gen_write(int cid) {
    static char fn[100];
    sprintf(fn, "data/%d.in", cid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", N);
    int len = s[1].length();
    printf("cid=%d, n=%d, len=%d\n", cid, N, len);
    assert(N * len <= 200000);
    for (int i = 1; i <= N; i ++) {
        assert(len == s[i].length());
        fprintf(f, "%s\n", s[i].c_str());
        s[i].clear();
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.ans", cid, cid);
    system(fn);
}


void gen_permu(int cid, int n, int len, int ty = 1) {
    n = min(n, 200000 / len);
    N = n;
    if (ty == 0) {
        N = 1;
        for (int i = 1; i <= len && i <= 8; i ++) {
            N = min(n, N * i);
        }
    }
    static char a[MAX_N];
    memset(a, 0, sizeof(a));
    for (int i = 0; i < len; i ++) {
        a[i] = 'a' + i % 26;
    }
    for (int i = 1; i <= N; i ++) {
        s[i] = a;
        int r = len;
        for (; r > 0 && Rand() % 2 == 0; r --);
        next_permutation(a, a + r);
    }
    if (ty) shuffle(s + 1, s + 1 + N, Rand);
    gen_write(cid); 
}
void gen_sort(int cid, int n, int len) {
    n = min(200000 / len, n);
    N = n;
    static char a[MAX_N], b[MAX_N];
    memset(a, 0, sizeof(a));
    memset(b, 0, sizeof(b));
    for (int i = 1; i <= N; i ++) {
        if (i == 1 || i == N / 2 + 1) {
            do {
                int t = ceil(sqrt(len));
                for (int i = 0; i < len; i ++) {
                    a[i] = 'a' + Rand() % 26;
                    if (i > 0 && Rand() % t) a[i] = a[i - 1];
                }
            } while (a[0] == a[len - 1]);
            for (int i = 1, m = len; i <= m; i ++) {
                int l = Rand() % len;
                int r = Rand() % len;
                if (l > r) swap(l, r);
                sort(a + l, a + r + 1);
            }
        }
        for (int j = 0; j < len; j ++) {
            b[j] = a[j];
        }
        if (i > 1) {
            for (int c = 0; c < 2;) {
                int l = Rand() % len;
                int r = Rand() % len;
                if (b[l] == b[r]) continue;
                swap(b[l], b[r]), c ++;
            }
        }
        s[i] = b;
    }
    shuffle(s + 1, s + 1 + N, Rand);
    gen_write(cid);
}
void gen_shuffle(int cid, int n, int len) {
    N = 200000 / len;
    N = min(N, n);
    static char a[MAX_N];
    memset(a, 0, sizeof(a));
    for (int i = 1; i <= N; i ++) {
        if (i == 1 || i == N / 2 + 1) {
            do {
                int t = ceil(sqrt(len));
                for (int i = 0; i < len; i ++) {
                    a[i] = 'a' + Rand() % 26;
                    if (i > 0 && Rand() % t <= 2) a[i] = a[i - 1];
                }
            } while (a[0] == a[len - 1]);
            for (int i = 1, m = min(1000000, len * len); i <= m; i ++) {
                int l, r;
                while (1) {
                    l = Rand() % len;
                    r = l - 5 + rand() % 10;
                    if (r < 0 || r >= len || l == r) continue;
                    if (l > r) swap(l, r);
                    break;
                }
                sort(a + l, a + r + 1);
            }
        }
        s[i] = a;
        while (1) {
            int l = Rand() % len;
            int r = l - 5 + rand() % 10;
            if (r < 0 || r >= len) continue;
            if (l > r) swap(l, r);
            shuffle(a + l, a + r + 1, Rand);
            break;
        }
    }
    shuffle(s + 1, s + 1 + N, Rand);
    gen_write(cid);
}
void gen_random(int cid, int n, int len) {
    n = min(200000 / len, n);
    N = n;
    static char a[MAX_N];
    memset(a, 0, sizeof(a));
    for (int i = 1; i <= N; i ++) {
        for (int j = 0; j < len; j ++) {
            a[j] = 'a' + Rand() % 26;
        }
        s[i] = a;
    }
    gen_write(cid);
}

int main() {
    Rand.seed(20211117);
    
    //sample
    int cid = 100;
    gen_permu   (++ cid, 24, 4, 0);
    gen_sort    (++ cid, 200, 5);

    //1-4
    cid = 0;
    gen_permu   (++ cid, 100, 5);
    gen_sort    (++ cid, 100, 100);
    gen_shuffle (++ cid, 100, 100);
    gen_random  (++ cid, 100, 100);

    //5-10
    gen_permu   (++ cid, 100, 2000);
    gen_sort    (++ cid, 100, 2000);
    gen_sort    (++ cid, 100, 2000);
    gen_shuffle (++ cid, 100, 2000);
    gen_shuffle (++ cid, 100, 2000);
    gen_random  (++ cid, 100, 2000);

    //11-16
    gen_permu   (++ cid, 20000, 10);
    gen_sort    (++ cid, 20000, 10);
    gen_sort    (++ cid, 20000, 10);
    gen_shuffle (++ cid, 20000, 10);
    gen_shuffle (++ cid, 20000, 10);
    gen_random  (++ cid, 20000, 10);

    //17-25
    gen_permu   (++ cid, 200000, 8);
    gen_permu   (++ cid, 200000, 100);
    gen_sort    (++ cid, 200000, 440);
    gen_sort    (++ cid, 200000, 10000);
    gen_shuffle (++ cid, 200000, 460);
    gen_shuffle (++ cid, 200000, 40);
    gen_shuffle (++ cid, 200000, 3125);
    gen_random  (++ cid, 200000, 3);
    gen_random  (++ cid, 200000, 200000);
}