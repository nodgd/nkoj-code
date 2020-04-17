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

int N, M;
int a[MAX_N], b[MAX_N];
int bro[MAX_N], son[MAX_N];
long long ans;

struct LeftistNode {
    int val, dis, ls, rs;
} node[MAX_N];
struct LeftistTree {
    int root, count, sum;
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
    void maintain() {
        while (sum > M) {
            sum -= node[root].val;
            count --;
            root = merge(node[root].ls, node[root].rs);
        }
    }
    void join(LeftistTree &t) {
        count += t.count;
        sum += t.sum;
        root = merge(root, t.root);
        t.count = 0;
        t.sum = 0;
        t.root = 0;
        maintain();
    }
} tr[MAX_N];

void dfs(int i) {
    node[i].val = a[i];
    node[i].dis = 1;
    tr[i].root = i;
    tr[i].sum = a[i];
    tr[i].count = 1;
    tr[i].maintain();
    for (int j = son[i]; j; j = bro[j]) {
        dfs(j);
        tr[i].join(tr[j]);
    }
    ans = max(ans, 1ll * tr[i].count * b[i]);
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        int fa = read_int();
        bro[i] = son[fa];
        son[fa] = i;
        a[i] = read_int();
        b[i] = read_int();
    }
    dfs(son[0]);
    printf("%lld\n", ans);
    return 0;
}