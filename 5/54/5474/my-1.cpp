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
const int MAX_SEG = 1 << 18 | 5;
const int MAX_TRIE = 100000000 + 5;
const int K = 16;

int N, M, E, Q;
int eval[MAX_N];
struct Query {
    int tl, tr, val, ans;
} q[MAX_N];

int root[MAX_N], total_node;
struct TrieNode {
    int cnt, son[2];
} node[MAX_TRIE];
void trie_insert(int &i, int k, int val) {
    node[++ total_node] = node[i];
    node[i = total_node].cnt ++;
    if (k >= 0) { 
        trie_insert(node[i].son[val >> k & 1], k - 1, val);
    }
}
int trie_query(int i0, int i1, int k, int val) {
    if (k < 0) {
        return 0;
    } else {
        int c = ~val >> k & 1;
        int t = node[node[i1].son[c]].cnt - node[node[i0].son[c]].cnt;
        if (t) {
            return trie_query(node[i0].son[c], node[i1].son[c], k - 1, val) ^ 1 << k;
        } else {
            return trie_query(node[i0].son[c ^ 1], node[i1].son[c ^ 1], k - 1, val);
        }
    }
}

vector<int> seg_e[MAX_SEG], seg_q[MAX_SEG];
void segment_insert_edit(int i, int l, int r, int k, int p)  {
    seg_e[i].push_back(k);
    if (l == r) {
        return;
    }
    int mid = l + r >> 1;
    if (p <= mid) {
        segment_insert_edit(i << 1, l, mid, k, p);
    } else {
        segment_insert_edit(i << 1 | 1, mid + 1, r, k, p);
    }
}
void segment_insert_query(int i, int l, int r, int k, int pl, int pr) {
    if (pl <= l && r <= pr) {
        seg_q[i].push_back(k);
        return;
    }
    int mid = l + r >> 1;
    if (pl <= mid) {
        segment_insert_query(i << 1, l, mid, k, pl, pr);
    }
    if (mid + 1 <= pr) {
        segment_insert_query(i << 1 | 1, mid + 1, r, k, pl, pr);
    }
}
void segment_solve(int i, int l, int r) {
    for (int j = 0; j < seg_e[i].size(); j ++) {
        trie_insert(root[j + 1] = root[j], K, eval[seg_e[i][j]]);
    }
    for (int k = 0; k < seg_q[i].size(); k ++) {
        int qk = seg_q[i][k];
        int jl = lower_bound(seg_e[i].begin(), seg_e[i].end(), q[qk].tl) - seg_e[i].begin();
        int jr = upper_bound(seg_e[i].begin(), seg_e[i].end(), q[qk].tr) - seg_e[i].begin();
        if (jl < jr) {
            int res = trie_query(root[jl], root[jr], K, q[qk].val);
            q[qk].ans = max(q[qk].ans, res);
        }
    }
    total_node = 0;
    if (l < r) {
        int mid = l + r >> 1;
        segment_solve(i << 1, l, mid);
        segment_solve(i << 1 | 1, mid + 1, r);
    }
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        int val = read_int();
        root[i] = root[i - 1];
        trie_insert(root[i], K, val);
    }
    for (int i = 1; i <= M; i ++) {
        int op = read_int();
        if (op == 0) {
            int p = read_int();
            eval[++ E] = read_int();
            segment_insert_edit(1, 1, N, E, p);
        } else {
            int pl = read_int();
            int pr = read_int();
            Q ++;
            q[Q].val = read_int();
            q[Q].tl = max(E - read_int() + 1, 1);
            q[Q].tr = E;
            q[Q].ans = trie_query(root[pl - 1], root[pr], K, q[Q].val);
            segment_insert_query(1, 1, N, Q, pl, pr);
        }
    }
    total_node = 0;
    segment_solve(1, 1, N);
    for (int i = 1; i <= Q; i ++) {
        printf("%d\n", q[i].ans);
    }
    return 0;
}