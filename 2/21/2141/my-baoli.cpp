#include <bits/stdc++.h>

using namespace std;

int N;
string s;
map<string, int> a;
struct Node {
    string s;
    int cnt;
};
vector<Node> b;

bool cmp(const Node &x, const Node &y) {
    long long xv = 1ll * x.s.length() * x.cnt;
    long long yv = 1ll * y.s.length() * y.cnt;
    if (xv != yv) {
        return xv < yv;
    } else {
        return x.s < y.s;
    }
}

int main() {
    cin >> s;
    N = s.length();
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; i + j - 1 <= N; j ++) {
            string t = s.substr(i - 1, j);
            if (a.count(t)) {
                a[t] ++;
            } else {
                a[t] = 1;
            }
        }
    }
    for (auto t: a) {
        b.push_back((Node) {t.first, t.second});
    }
    sort(b.begin(), b.end(), cmp);
    int M, K, n = b.size();
    cin >> M >> K;
    for (int i = 1; i <= M; i ++) {
        printf("%lld%c", 1ll * b[n - i].s.length() * b[n - i].cnt, i < M ? ' ' : '\n');
    }
    printf("%lld %s\n", 1ll * b[K - 1].s.length() * b[K - 1].cnt, b[K - 1].s.c_str());
    // for (int i = 1; i <= K; i ++) {
    //     printf("%d:  %lld %s\n", i, 1ll * b[i - 1].s.length() * b[i - 1].cnt, b[i - 1].s.c_str());
    // }
    return 0;
}