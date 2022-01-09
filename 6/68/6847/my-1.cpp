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
const int INF32 = 1e9;

int N, M;
struct Heap {
    priority_queue<int> a, b;
    inline void push(int x) {
        a.push(x);
    }
    inline void pop(int x) {
        b.push(x);
    }
    inline int top() {
        for (; a.size() && b.size() && a.top() == b.top(); a.pop(), b.pop());
        return a.size() ? a.top() : 0;
    }
} pq[MAX_N];
struct SplayNode {
    int son[2], fath;
    int val, sum, ansl, ansr;
} node[MAX_N];

namespace LCT {
    inline bool not_root(int i) {
        int j = node[i].fath;
        return i == node[j].son[0] || i == node[j].son[1];
    }
    inline int which_son(int i) {
        int j = node[i].fath;
        return i == node[j].son[1];
    }
    void update(int i) {
        SplayNode &a = node[i];
        SplayNode &b = node[a.son[0]], &c = node[a.son[1]];
        a.sum = b.sum + a.val + c.sum;
        int t = max(pq[i].top(), 0);
        a.ansl = max(b.ansl, b.sum + a.val + max(c.ansl, t));
        a.ansr = max(c.ansr, max(b.ansr, t) + a.val + c.sum);
    }
    void rotate(int i) {
        int c = which_son(i);
        int j = node[i].fath;
        int k = node[j].fath;
        if (not_root(j)) node[k].son[which_son(j)] = i;
        node[i].fath = k;
        node[j].fath = i;
        node[node[i].son[c ^ 1]].fath = j;
        node[j].son[c] = node[i].son[c ^ 1];
        node[i].son[c ^ 1] = j;
        update(j), update(i);
    }
    void splay(int i) {
        for (int j; not_root(i); rotate(i)) {
            if (not_root(j = node[i].fath)) {
                rotate(j);
            }
        }
    }
    void access(int i) {
        for (int j = 0; i; j = i, i = node[i].fath) {
            splay(i);
            if (j) pq[i].pop(node[j].ansl);
            swap(j, node[i].son[1]);
            if (j) pq[i].push(node[j].ansl);
            update(i);
        }
    }
}

int main() {
    N = read_int(), M = read_int();
    for (int i = 2; i <= N; i ++) {
        node[i].fath = read_int();
    }
    for (int i = 1; i <= N; i ++) {
        node[i].val = read_int();
    }
    node[0].ansl = node[0].ansr = -INF32;
    for (int i = N; i >= 1; i --) {
        LCT::update(i);
        if (i > 1) pq[node[i].fath].push(node[i].ansl);
    }
    for (int i = 1; i <= M; i ++) {
        int op = read_int(), x = read_int();
        LCT::access(x), LCT::splay(x);
        if (op == 1) {
            printf("%d\n", node[x].ansr);
        } else {
            node[x].val = read_int();
            LCT::update(x);
        }
    }
    return 0;
}