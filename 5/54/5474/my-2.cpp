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
const int MAX_SEG = 2000000 + 5;
const int MAX_TRIE = 30000000 + 5;
const int K = 16;

int N, M, E;
int seg_root[MAX_N], total_seg;
struct SegmentNode {
    int root, ls, rs;
} seg_node[MAX_SEG];
int trie_root[MAX_N], total_trie;
struct TrieNode {
    int cnt, son[2];
} trie_node[MAX_TRIE];

void trie_insert(int &i, int k, int val) {
    trie_node[++ total_trie] = trie_node[i];
    trie_node[i = total_trie].cnt ++;
    if (k >= 0) {
        int c = val >> k & 1;
        trie_insert(trie_node[i].son[c], k - 1, val);
    }
}
void segment_insert(int &i, int l, int r, int pos, int val) {
    seg_node[++ total_seg] = seg_node[i];
    trie_insert(seg_node[i = total_seg].root, K, val);
    if (l == r) {
        return;
    }
    int mid = l + r >> 1;
    if (pos <= mid) {
        segment_insert(seg_node[i].ls, l, mid, pos, val);
    } else {
        segment_insert(seg_node[i].rs, mid + 1, r, pos, val);
    }
}
int trie_query(int i0, int i1, int k, int val) {
    if (k < 0) {
        return 0;
    }
    int c = ~val >> k & 1;
    int t = trie_node[trie_node[i1].son[c]].cnt - 
            trie_node[trie_node[i0].son[c]].cnt;
    if (t) {
        return trie_query(trie_node[i0].son[c], trie_node[i1].son[c], k - 1, val) ^ 1 << k;
    } else {
        return trie_query(trie_node[i0].son[c ^ 1], trie_node[i1].son[c ^ 1], k - 1, val);
    }
}
int segment_query(int i0, int i1, int l, int r, int pl, int pr, int val) {
    if (pl <= l && r <= pr) {
        int t = trie_node[seg_node[i1].root].cnt - 
                trie_node[seg_node[i0].root].cnt;
        if (t) {
            return trie_query(seg_node[i0].root, seg_node[i1].root, K, val);
        } else {
            return -1;
        }
    }
    int mid = l + r >> 1, res = -1;
    if (pl <= mid) {
        res = max(res, segment_query(seg_node[i0].ls, seg_node[i1].ls, l, mid, pl, pr, val));
    }
    if (mid + 1 <= pr) {
        res = max(res, segment_query(seg_node[i0].rs, seg_node[i1].rs, mid + 1, r, pl, pr, val));
    }
    return res;
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        int x = read_int();
        trie_insert(trie_root[i] = trie_root[i - 1], K, x);
    }
    for (int i = 1; i <= M; i ++) {
        int op = read_int();
        if (op == 0) {
            int pos = read_int();
            int val = read_int();
            seg_root[E + 1] = seg_root[E];
            segment_insert(seg_root[++ E], 1, N, pos, val);
        } else {
            int pl = read_int();
            int pr = read_int();
            int val = read_int();
            int El = max(E - read_int(), 0);
            int res0 = trie_query(trie_root[pl - 1], trie_root[pr], K, val);
            int res1 = segment_query(seg_root[El], seg_root[E], 1, N, pl, pr, val);
            printf("%d\n", max(res0, res1));
        }
    }
    return 0;
}