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

int N, M, a[MAX_N];
struct LeftistNode {
    int val, dis, ls, rs;
} node[MAX_N];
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

struct Segment {
    int l, r, root, count;
} s[MAX_N];

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        assert(1 <= a[i] && a[i] <= 1000000000);
    }
    for (int i = 1; i <= N; i ++) {
        node[i].val = a[i];
        node[i].dis = 1;
        int l = i, root = i, count = 1;
        while (M && node[s[M].root].val > node[root].val) {
            root = merge(root, s[M].root);
            count += s[M].count;
            l = s[M].l;
            M --;
            while (count > i - l + 2 >> 1) {
                root = merge(node[root].ls, node[root].rs);
                count --;
            }
        }
        M ++;
        s[M].l = l;
        s[M].r = i;
        s[M].root = root;
        s[M].count = count;
    }
    long long ans = 0;
    for (int i = 1; i <= M; i ++) {
        int y = node[s[i].root].val;
        for (int j = s[i].l; j <= s[i].r; j ++) {
            ans += abs(a[j] - y);
        }
    }
    printf("%lld\n", ans);
    return 0;
}