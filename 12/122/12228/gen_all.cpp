#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(12228);
int pid;
char fn[1000];

const int MAX_K = 500000 + 5;

void gen_one(int N, int K) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *fin = fopen(fn, "w");

    static char s[MAX_K];
    queue<pair<int,int>> q;
    q.push(make_pair(1, K));
    while (q.size()) {
        int l = q.front().first;
        int r = q.front().second;
        q.pop();
        if (l > r) continue;
        s[l] = '(', s[r] = ')';
        int ty = Rand() % 100, m;
        if (ty < 97 || r == l + 1) {
            q.push(make_pair(l + 1, r - 1));
        } else {
            m = Rand() % (r - l - 1 >> 1) * 2 + l + 1;
            if (ty == 97) m = l + 1;
            if (ty == 98) m = r - 2;
            // printf("l=%d,r=%d, ty=%d,m=%d\n", l, r, ty, m);
            assert(m - l & 1), assert(m < r);
            s[m] = ')', s[m + 1] = '(';
            if (l + 1 < m - 1) q.push(make_pair(l + 1, m - 1));
            if (m + 2 < r - 1) q.push(make_pair(m + 2, r - 1));
        }
    }
    for (int i = 1, t = 0; i <= K; i ++) {
        if (s[i] == '(') {
            t ++;
        } else if (s[i] == ')') {
            t --;
            assert(t >= 0);
        } else {
            assert(0);
        }
    }

    s[K + 1] = 0;
    fprintf(fin, "%d %d\n", N, K);
    fprintf(fin, "%s", s + 1);

    fclose(fin);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(233, 2);
    gen_one(233, 10);
    gen_one(5e5, 1e5);
    gen_one(2e6, 1e5);
    return 0;
}