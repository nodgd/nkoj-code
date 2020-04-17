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

const int MAX_N = 300000 + 5;

int N;
int fath[MAX_N], son[MAX_N], bro[MAX_N], size[MAX_N];
int a[MAX_N], b[MAX_N];
long long ans;

struct LeftistNode {
    int val, dis, ls, rs;
} node[MAX_N << 1];
struct LeftistTree {
    int root, count;
    int merge(int i, int j) {
        if (!i || !j) {
            return i + j;
        }
        if (node[i].val < node[j].val) {
            swap(i, j);
        }
        node[i].rs = merge(node[i].rs, j);
        if (node[node[i].ls].dis < node[node[i].rs].dis) {
            swap(node[i].ls, node[i].rs);
        }
        node[i].dis = node[node[i].rs].dis + 1;
        return i;
    }
    void insert(int i) {
        node[i].dis = 1;
        count ++;
        root = merge(root, i);
    }
    int top() {
        return node[root].val;
    }
    void pop() {
        count --;
        root = merge(node[root].ls, node[root].rs);
    }
    void join(LeftistTree &tr) {
        root = merge(root, tr.root);
        count += tr.count;
        tr.root = 0;
        tr.count = 0;
    }  
};
LeftistTree med[MAX_N];     //连通块的中位数，节点权值=a[i]，大根
LeftistTree nei[MAX_N];     //连通块的“儿子连通块”的根节点，节点权值=儿子连通块的中位数，大根

int main() {
    N = read_int();
    for (int i = 2; i <= N; i ++) {
        fath[i] = read_int();
        bro[i] = son[fath[i]];
        son[fath[i]] = i;
    }
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        size[i] = 1;
    }
    //自底向上合并
    for (int i = N; i >= 1; i --) {
        node[i].val = a[i];
        med[i].insert(i);
        while (nei[i].root && med[i].top() < nei[i].top()) {
            int j = nei[i].root - N;
            nei[i].pop();
            nei[i].join(nei[j]);
            med[i].join(med[j]);
            size[i] += size[j];
            size[j] = 0;
            while (med[i].count > size[i] + 1 >> 1) {
                med[i].pop();
            }
        }
        node[i + N].val = med[i].top();
        nei[fath[i]].insert(i + N);
    }
    //自顶向下统计答案，因为每块的中位数在med[块根]里
    for (int i = 1; i <= N; i ++) {
        b[i] = med[i].root ? med[i].top() : b[fath[i]];
        ans += abs(a[i] - b[i]);
    }
    printf("%lld\n", ans);
    return 0;
}