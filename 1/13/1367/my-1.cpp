#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 300000 + 5;
const int MAX_M = 5000 + 5;
const int MAX_AC = 13000000 + 5;

int N, M;
char a[MAX_N], b[MAX_M];
int blen[MAX_M], f[MAX_N], g[MAX_N];
int root = 1, total = 1;
struct Node {
    short ch, end;
    int son, bro, fail;
} node[MAX_AC];

void insert(int id) {
    int len = strlen(b + 1), p = root;
    for (int i = 1; i <= len; i ++) {
        int ch = b[i] - 'a', q = node[p].son;
        for ( ; q && node[q].ch != ch; q = node[q].bro);
        if (!q) {
            q = ++ total;
            node[q].ch = ch;
            node[q].bro = node[p].son;
            node[p].son = q;
        }
        p = q;
    }
    node[p].end = len;
}
void build() {
    queue<int> que;
    que.push(root);
    node[root].fail = root;
    while (que.size()) {
        int p = que.front();
        que.pop();
        for (int np = node[p].son; np; np = node[np].bro) {
            int q, nq;
            for (q = node[p].fail; ; q = node[q].fail) {
                for (nq = node[q].son; nq && node[nq].ch != node[np].ch; nq = node[nq].bro);
                if (nq || q == root) break;
            }
            node[np].fail = nq = nq && nq != np ? nq : root;
            node[np].end = max(node[np].end, node[nq].end);
            que.push(np);
        }
    }
}

int main() {
    scanf("%d", &N);
    scanf("%s", a + 1);
    scanf("%d", &M);
    for (int i = 1; i <= M; i ++) {
        scanf("%s", b + 1);
        insert(i);
    }
    build();
    for (int j = 1; j <= N; j ++) {
        g[j] = 1e9;
    }
    int p = root, np;
    for (int i = 1; i <= N; i ++) {
        for (int ch = a[i] - 'a'; ; p = node[p].fail) {
            for (np = node[p].son; np && node[np].ch != ch; np = node[np].bro);
            if (np || p == root) break;
        }
        p = np ? np : root;
        f[i] = f[i - 1] + 1;
        if (int len = node[p].end) {
            f[i] = min(f[i], f[i - len]);
            for (int j = i - len + 1; j <= N; j += j & -j) {
                f[i] = min(f[i], g[j]);
            }
        }
        for (int j = i; j >= 1; j -= j & -j) {
            g[j] = min(g[j], f[i]);
        }
    }
    printf("%d\n", f[N]);
    return 0;
}