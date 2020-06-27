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
inline int read_string(char* s) {
    char* s0 = s;
    for (char ch = read_char(); ch > ' '; ch = read_char()) {
        *s ++ = ch;
    }
    return s - s0;
}

const int MAX_N = 100000 + 5;
const int MAX_LEN = 300000 + 5;
const int MAX_SEG = 5000000 + 5;

int N;
int snext[MAX_N], tid[MAX_N], dfn[MAX_N][2], dfn_;
char s[MAX_LEN];

int Root, total_node;
struct TrieNode {
    int son[26], last;
} node[MAX_LEN];
void trie_insert(int I) {
    int len = read_string(s + 1);
    int k = Root;
    for (int i = len; i >= 1; i --) {
        int c = s[i] - 'a';
        if (!node[k].son[c]) {
            node[k].son[c] = ++ total_node;
        }
        k = node[k].son[c];
    }
    snext[I] = node[k].last;
    node[k].last = I;
}
void trie_dfs(int k) {
    if (node[k].last) {
        tid[++ dfn_] = k;
        for (int i = node[k].last; i; i = snext[i]) {
            dfn[i][0] = dfn_;
        }
    }
    for (int c = 0; c < 26; c ++) {
        if (node[k].son[c]) {
            trie_dfs(node[k].son[c]);
        }
    }
    for (int i = node[k].last; i; i = snext[i]) {
        dfn[i][1] = dfn_;
    }
}

int seg_root[MAX_N];
struct SegmentNode {
    int ls, rs, cnt;
} seg[MAX_SEG];
void segment_insert(int &i, int l, int r, int pos) {
    seg[++ total_node] = seg[i];
    seg[i = total_node].cnt ++;
    if (l == r) {
        return;
    }
    int mid = l + r >> 1;
    if (pos <= mid) {
        segment_insert(seg[i].ls, l, mid, pos);
    } else {
        segment_insert(seg[i].rs, mid + 1, r, pos);
    }
}
int segment_query(int ql, int qr, int k) {
    int i = seg_root[ql - 1];
    int j = seg_root[qr];
    if (seg[j].cnt - seg[i].cnt < k) {
        return -1;
    }
    int l = 1, r = N;
    while (l < r) {
        int mid = l + r >> 1;
        int l_cnt = seg[seg[j].ls].cnt - seg[seg[i].ls].cnt;
        if (k <= l_cnt) {
            i = seg[i].ls;
            j = seg[j].ls;
            r = mid;
        } else {
            i = seg[i].rs;
            j = seg[j].rs;
            k -= l_cnt;
            l = mid + 1;
        }
    }
    return l;
}

int main() {
    N = read_int();
    Root = ++ total_node;
    for (int i = 1; i <= N; i ++) {
        trie_insert(i);
    }
    trie_dfs(Root);
    total_node = 0;
    for (int i = 1; i <= dfn_; i ++) {
        seg_root[i] = seg_root[i - 1];
        for (int j = node[tid[i]].last; j; j = snext[j]) {
            segment_insert(seg_root[i], 1, N, j);
        }
    }
    for (int i = 1; i <= N; i ++) {
        int k = read_int();
        int res = segment_query(dfn[i][0], dfn[i][1], k);
        printf("%d\n", res);
    }
    return 0;
}