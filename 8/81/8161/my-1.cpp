#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}

const int MAX_N = 100000 + 5;
const int P = 1000000007;

int T, TT, N;
int p25[26];
struct Permu {
    char f[26];  //原来的i现在在f[i]
    Permu(int k = 0) {
        clear(); 
        if (k) {
            int x = (k - 1) / (T - 1) + 1;
            int y = (k - 1) % (T - 1) + 1;
            int a = (x - 1) * T + y;
            x = f[a];
            f[a] = f[a + 1];
            f[a + 1] = f[a + 1 + T];
            f[a + 1 + T] = f[a + T];
            f[a + T] = x;
        }
    }
    inline void clear() {
        for (int i = 1; i <= TT; i ++) f[i] = i;
    }
    inline Permu operator * (const Permu &b) const {
        Permu c;
        for (int i = 1; i <= TT; i ++) c.f[i] = b.f[f[i]];
        return c;
    }
    inline void operator *= (const Permu &b) {
        *this = *this * b;
    }
    inline void power(int b) {
        static int g[26], p[26];
        for (int i = 1; i <= TT; i ++) g[i] = p[i] = 0;
        for (int i = 1; i <= TT; i ++) {
            if (g[i]) continue;
            int j = i, c = 0, d;
            do {
                p[c ++] = j, j = f[j];
            } while (j != i);
            d = b % c, j = i;
            do {
                g[j] = p[d];
                d ++, d -= d == c ? c : 0;
                j = f[j];
            } while (j != i);
        }
        for (int i = 1; i <= TT; i ++) f[i] = g[i];
    }
    int hash() {
        int res = 0;
        for (int i = 1; i <= TT; i ++) {
            res = (res + 1ll * i * p25[f[i] - 1]) % P;
        }
        return res;
    }
    void print() {
        printf("{");
        for (int i = 1; i <= TT; i ++) printf("%d,", (int)f[i]);
        printf("}  ");
        printf("hash=%d\n", hash());
    }
};

struct TreapNode {
    int up, son[2], siz;
    Permu key, sum;
} node[100000 + 5];
struct Treap {
    int root, tot;

    int hash() {
        return node[root].sum.hash();
    }
    void update(int i) {
        node[i].siz = node[node[i].son[0]].siz + node[node[i].son[1]].siz + 1;
        node[i].sum = node[node[i].son[0]].sum * node[i].key * node[node[i].son[1]].sum;
    }
    void rotate(int &i, int d) {
        int j = node[i].son[d ^ 1];
        node[i].son[d ^ 1] = node[j].son[d];
        node[j].son[d] = i;
        update(i), update(j);
        i = j;
    }
    void insert(int &i, int pos, const Permu &p) {
        if (!i) {
            i = ++ tot;
            node[i].key = node[i].sum = p;
            node[i].siz = 1;
            node[i].up = rand();
            return;
        }
        node[i].siz ++;
        int l_siz = node[node[i].son[0]].siz;
        if (pos <= l_siz) {
            insert(node[i].son[0], pos, p);
            if (node[i].up < node[node[i].son[0]].up) {
                rotate(i, 1);
            }
        } else {
            insert(node[i].son[1], pos - l_siz - 1, p);
            if (node[i].up < node[node[i].son[1]].up) {
                rotate(i, 0);
            }
        }
        update(i);
    }

    void dfs_print(int i) {
        if (!i) return;
        dfs_print(node[i].son[0]);
        printf("%d");
        node[i].key.print();
        dfs_print(node[i].son[1]);
    }
    void print() {
        dfs_print(root);
    }
} tr;

int main() {
    T = read_int(), N = read_int();
    TT = T * T;
    for (int i = p25[0] = 1; i <= TT; i ++) {
        p25[i] = p25[i - 1] * 25ll % P;
    }
    node[0].key = node[0].sum = Permu();
    for (int i = 1; i <= N; i ++) {
        int pos = read_int();
        if (pos == -1) {
            int res = tr.hash();
            printf("%d\n", res);
        } else {
            Permu p;
            int m = read_int(), k = read_int();
            for (int i = 1; i <= k; i ++) {
                int a = read_int();
                p *= Permu(a);
            }
            p.power(m);
            tr.insert(tr.root, pos, p);
        }

        // tr.print();
        // if (i > 100) break;
    }
    return 0;
}
