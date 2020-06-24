#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 50 + 5;

int M, N;
int elast[MAX_N], sam[MAX_N];
struct Edge {
    int y, next;
} e[MAX_N << 1];
string tr[MAX_N];

string dfs(int u, int fa) {
    vector<string> vs;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
            vs.push_back(dfs(v, u));
        }
    }
    sort(vs.begin(), vs.end());
    string s = "0";
    for (string &t: vs) {
        s += t;
    }
    s += "1";
    return s;
}

int main() {
    scanf("%d", &M);
    for (int k = 1; k <= M; k ++) {
        scanf("%d", &N);
        for (int i = 1, j = 1, fa; i <= N; i ++) {
            scanf("%d", &fa);
            if (fa) {
                e[j].y = i;
                e[j].next = elast[fa];
                elast[fa] = j ++;
                e[j].y = fa;
                e[j].next = elast[i];
                elast[i] = j ++;
            }
        }
        tr[k] = dfs(1, 0);
        for (int i = 2; i <= N; i ++) {
            string tmp = dfs(i, 0);
            if (tr[k] > tmp) {
                tr[k] = tmp;
            }
        }
        for (int i = 1; i <= N; i ++) {
            elast[i] = 0;
        }
        sam[k] = k;
        for (int i = 1; i < k; i ++) {
            if (tr[i] == tr[k]) {
                sam[k] = i;
                break;
            }
        }
        printf("%d\n", sam[k]);
    }
    return 0;
}