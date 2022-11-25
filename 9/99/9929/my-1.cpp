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

typedef long long i64;
const int MAX_N = 3000 + 5;
const int MAX_TRIE = 3000 * 3001 + 5;

int N, M;
i64 Ans, ans;
char s[MAX_N][MAX_N];
int root, total;
struct Node {
    int son[2], cnt;
} node[MAX_TRIE];

inline int cn2(int n) {
    return n * (n - 1) >> 1;
}
int trie_merge(int i, int j) {
    if (!i || !j) return i | j;
    ans -= cn2(node[i].cnt) + cn2(node[j].cnt);
    node[i].cnt += node[j].cnt;
    ans += cn2(node[i].cnt);
    node[i].son[0] = trie_merge(node[i].son[0], node[j].son[0]);
    node[i].son[1] = trie_merge(node[i].son[1], node[j].son[1]);
    return i;
}
int main() {
    read_int(), N = read_int(), M = read_int();
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            s[i][j] = s[i][j - 1] ^ read_int() & 1;
        }
    }
    root = ++ total;
    for (int j = 0; j <= M; j ++) {
        int p = root;
        for (int i = 1; i <= N; i ++) {
            int &np = node[p].son[s[i][j]];
            np = np ? np : ++ total;
            node[p = np].cnt ++;
        }
    }
    for (int i = root + 1; i <= total; i ++) {
        ans += cn2(node[i].cnt);
    }
    Ans += ans;
    for (int i = 2; i <= N; i ++) {
        root = trie_merge(node[root].son[0], node[root].son[1]);
        ans -= cn2(node[root].cnt), Ans += ans;
    }
    Ans = 1ll * cn2(N + 1) * cn2(M + 1) - Ans;
    printf("%lld\n", Ans);
    return 0;
}