#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(9288);
char fn[1000];
const int MAX_N = 2e6;
int c[MAX_N];
vector<int> a, b;
vector<pair<int,int>> s;

int main() {
    for (int pid = 1; pid <= 3; pid ++) {
        sprintf(fn, "%d.in", pid);
        FILE *f = fopen(fn, "w");

        int N = 1e6;
        if (pid == 1) N = 1e2;
        int L = 1e7;
        
        for (int i = 1; i <= N + N; i ++) {
            c[i] = Rand() % (L << 1 | 1) - L;
        }
        sort(c + 1, c + 1 + N + N);
        for (int i = 1; i <= N + N; i ++) {
            if (a.size() == N || a.size() > b.size() + 10 && Rand() % 2) {
                b.push_back(c[i]);
            } else {
                a.push_back(c[i]);
            }
        }
        for (int i = 0; i < N; i ++) {
            s.push_back(make_pair(a[i], b[i]));
            assert(a[i] < b[i]);
        }
        // shuffle(s.begin(), s.end(), Rand);

        fprintf(f, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            fprintf(f, "%d %d\n", s[i].first, s[i].second);
        }
        s.clear();
        a.clear();
        b.clear();
    }
    return 0;
}