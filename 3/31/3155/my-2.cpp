#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 300000 + 5;

int N, top;
struct LeftistNode {
    int val, dis, ls, rs;
} node[MAX_N];
struct Segment {
    int l, r, root, count;
} s[MAX_N];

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

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &node[i].val);
        node[i].dis = 1;    //直接读到节点里面，顺便初始化节点的dis
    }
    for (int i = 1; i <= N; i ++) {
        int l = i, ro = i, cnt = 1;    //当前的要插入的区间
        while (top && node[s[top].root].val >= node[ro].val) {
            ro = merge(s[top].root, ro);
            cnt += s[top].count;
            l = s[top].l;
            top --;
            while (cnt > (i - l + 2) >> 1) {
                ro = merge(node[ro].ls, node[ro].rs);
                cnt --;
            }
        }
        top ++;
        s[top].l = l;
        s[top].r = i;
        s[top].root = ro;
        s[top].count = cnt;
    }
    long long ans = 0;
    for (int i = 1; i <= top; i ++) {
        int l = s[i].l;
        int r = s[i].r;
        int v = node[s[i].root].val;    //a[l ~ r]都碾压成中位数v
        for (int j = l; j <= r; j ++) {
            ans += abs(node[j].val - v);
        }
    }
    printf("%lld\n", ans);
    return 0;
}