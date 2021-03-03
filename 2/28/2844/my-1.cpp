#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 300000 + 15;

namespace PalindromicTree {
    struct Node {
        int son[26], len, fail, cnt;
    } node[MAX_N];
    int rt0, rt1, total_node, last;
    void init() {
        node[rt0 = 1].len = 0;
        node[rt1 = 2].len = -1;
        node[rt0].fail = rt1;
        total_node = last = 2;
    }
    void extent(const char s[], int i) {
        int p = last;
        for (; s[i] != s[i - node[p].len - 1]; p = node[i].fail);
        printf("i=%d last=%d, p=%d\n", i, last, p);
        fflush(stdout);
        int q = node[p].son[s[i] - 'a'];
        if (q) {
            node[last = q].cnt ++;
        } else {
            q = last = ++ total_node;
            node[p].son[s[i] - 'a'] = q;
            node[q].len = node[p].len + 2;
            node[q].cnt ++;
            if (p == rt1) {
                node[q].fail = rt0;
            } else {
                do {
                    p = node[p].fail;
                    printf("..\n");
                } while (s[i] != s[i - node[p].len - 1]);
                node[q].fail = node[p].son[s[i] - 'a'];
            }
        }
        printf("..\n");
    }
    void solve() {
        long long ans = 0;
        for (int i = total_node; i > 1; i --) {
            node[node[i].fail].cnt += node[i].cnt;
            ans = max(ans, 1ll * node[i].len * node[i].cnt);
        }
        printf("%lld\n", ans);
    }
}

int main() {
    static char s[MAX_N];
    scanf("%s", s + 1);
    int n = strlen(s + 1);
    PalindromicTree::init();
    for (int i = 1; i <= n; i ++) {
        PalindromicTree::extent(s, i);
    }
    PalindromicTree::solve();
    return 0;
}