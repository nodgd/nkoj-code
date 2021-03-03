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

const int MAX_N = 200000 + 5;

int N, A, B;
pair<int,int> a[MAX_N];
int go[MAX_N];
long long ans_cost;
vector<pair<int,int>> ans;

inline void swap_one(int i, int j) {
    ans_cost += A * abs(i - j) + B;
    ans.push_back(make_pair(j, i));
    swap(go[i], go[j]);
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i].first = read_int();
        a[i].second = i;
    }
    A = read_int();
    B = read_int();
    sort(a + 1, a + 1 + N);
    for (int i = 1; i <= N; i ++) {
        go[a[i].second] = i;
    }
    for (int i = 1; i <= N; i ++) {
        if (go[i] < i) {
            stack<int> s;
            for (int j = go[i]; j < i; j = go[j]) {
                s.push(j);
            }
            for (int j = i; !s.empty();) {
                swap_one(j, s.top());
                j = s.top(), s.pop();
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        assert(go[i] == i);
    }
    printf("%lld\n", ans_cost);
    printf("%d\n", (int) ans.size());
    for (int i = 0; i < (int) ans.size(); i ++) {
        printf("%d %d\n", ans[i].first, ans[i].second);
    }
    return 0;
}